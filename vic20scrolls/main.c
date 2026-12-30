/*
* VIC-20 +32K Scrolls (cc65).
* 12x8 viewport on a wrapping 1024-cell playfield from CASTLE.LVL.
* (c) 1996 by Chris Busch All Rights Reserved
* No warranties expressed or implied.
* Screen $1000, color $9400, charset $1400 (POKE 36869,205). VICE: xvic -memory all
*/

#include <vic20.h>
#include <conio.h>
#include <peekpoke.h>
#include "charset.h"
#include "level.h"

//#define SIDEBYSIDE

#ifdef SIDEBYSIDE

    #define VIEW_W       9
    #define VIEW_H       9

#else

    #define VIEW_W       11
    #define VIEW_H       11

#endif

/* cputc turns PETSCII 0xA0+slot into screen code TILE_BASE+slot (bank 0). */
#define G_PLAYER "\xA1" /* 0xA0 + TILE_PLAYER */
#define G_SCROLL "\xA2" /* 0xA0 + TILE_SCROLL */
#define G_KEY    "\xA5" /* 0xA0 + TILE_KEY */
#define G_PATROL "\xA6" /* 0xA0 + TILE_PATROL */
#define G_SEEKER "\xA7" /* 0xA0 + TILE_SEEKER */
#define G_BOMB   "\xA8" /* 0xA0 + TILE_BOMB */
#define G_DOOR   "\xAC" /* 0xA0 + TILE_DOOR */
#define G_COIN   "\xAD" /* 0xA0 + TILE_COIN */
#define G_FIRE   "\xA3" /* 0xA0 + TILE_FIRE */
/* Each line except the last is 22 characters. cputc wraps after that column. */
#define HELP_TEXT  G_PLAYER " seeks " G_SCROLL "," \
                   "get " G_COIN "," \
                   "unlock" G_DOOR " with " G_KEY " " \
                   "avoid " G_PATROL " " G_SEEKER " " G_BOMB G_FIRE "!" \
                   "Use Joystick or WAXD, cntrl fires. H to hop."
                
#define HELP_LEN   22
#define HELP_ROWS  5

#define NDX          0xC6u  /* Kernal: keyboard buffer count */
#define KEY_I        12
#define KEY_J        20
#define KEY_L        21

#define TF_SMOOSH    4

static char* COPYRIGHT="Scrolls(c)1996 CBusch";
static unsigned char mapIndex;
static unsigned char liveLevel;
static unsigned char running=0;

static char fireHolds=0;
#define BULLET_RANGE 4
#define MAX_BULLETS (BULLET_RANGE+BULLET_RANGE)

#define MAX_RUNNING 32


#define SCROLLS 1
#define DIR_ANIMATION

#include "../vic20engine/engine.h"

static const unsigned char tileFlags[16] = {
    0 | TF_SMOOSH,                          /* blank */
    TF_SOLID,                               /* player (map X start, P humans) */
    TF_SOLID,                               /* scroll */
    TF_SOLID ,                              /* lava */
               TF_SHOOTABLE | TF_SMOOSH,    /* stain */
    TF_SOLID,                               /* key */
    TF_SOLID | TF_SHOOTABLE | TF_SMOOSH,    /* patrol (map tile falls) */
    TF_SOLID | TF_SHOOTABLE | TF_SMOOSH,    /* seeker */
    TF_SHOOTABLE |            TF_SMOOSH,    /* bomb */
    0,                                       /* cloud / bullet pic (B) */
    TF_SOLID | TF_SHOOTABLE | TF_SMOOSH,    /* falling wall (t) */
    TF_SOLID,                               /* brick */
    TF_SOLID,                               /* door */
    0,                                      /* coin */
    TF_SOLID | TF_SHOOTABLE,                /* wall */
    0                                       /* unused slot 15 */
};

static void playEmptyClick(void)
{
    POKE(VIC_SOPRANO, 0);
    POKE(VIC_ALTO, 0);
    POKE(VIC_BASS, 0);
    POKE(VIC_NOISE, 240);       // High-frequency noise spike
    POKE(VIC_VOLUME, 0x0F);
    sfxDur = 1;                 // Keep duration at 1 frame for a tight snap
}

static void playClick2(void)
{
    POKE(VIC_BASS, 200);
    POKE(VIC_ALTO, 0);
    POKE(VIC_NOISE, 0);
    POKE(VIC_SOPRANO,0);
    POKE(VIC_VOLUME, 6);
    sfxDur = 1;
}

static void shootCell(unsigned int dest, unsigned char hit)
{
    if (hit == TILE_BLOOD) {
        playfield[dest] = 0;
        return;
    }
    if( hit== TILE_FIRE){
        playBash();
        playfield[dest] = TILE_BRICK;
        return;
    }
    if (!(tileFlags[hit] & TF_SHOOTABLE)) {
        return;
    }
    if( hit == TILE_PATROL){
        playKill();
        playfield[dest]=TILE_SEEKER; //MONSTER GETS MAD
        return;
    }else if (hit == TILE_SEEKER) {
        splatMonster(dest);
        playKill();
        return;
    }
    playfield[dest] = TILE_BLOOD;
    if (hit == TILE_BOMB) {
        addScore(1);
        playKill();
        putTileRandomly(TILE_TREE);
    }else if(hit==TILE_TREE || hit== TILE_WALL){
        playBash();
    }
}




static void moveMonsters(unsigned char raster) //FLAT
{
    unsigned char id;
    unsigned char dir;
    unsigned char packed;
    unsigned int dest;
    //unsigned int d;

    //skipping off screen scanning does not help
    // d=(spotxy-playerxy) & MAP_WRAP;
    //if( d > VIEW_H/2*32+32 && d<MAP_CELLS-(VIEW_H/2*32+32)-SPOT_STRIDE-SPOT_STRIDE){
    //    spotxy+=SPOT_STRIDE * (((32-VIEW_H)*32)/SPOT_STRIDE-1);
    // }
    steps=0;
    while (steps<SPOT_STEPS
        && VIC.rasterline != raster
        && VIC.rasterline != raster+1
    ) {
        steps++;
        spotxy = (spotxy + SPOT_STRIDE) & MAP_WRAP;
        id = (unsigned char)(playfield[spotxy] & CELL_ID_FILTER);

        #ifdef COIN_MOVE
        if( id==TILE_COIN){
            dir = seekerDir(spotxy);
            dir=(dir+1) & 3; //to avoid pirates!
            dest = (spotxy + dirDelta[dir]) & MAP_WRAP;
            packed = (unsigned char)(id | (dir << 4));
            if (tryMove(spotxy, dest, packed)) {
            } else {
                playfield[spotxy] = packed; //remember the dir
            }
            continue;
        }
        #endif
        #ifdef SCROLL_MOVE
        if( id==TILE_SCROLL){
            dir = randDir();
            dest = (spotxy + dirDelta[dir]) & MAP_WRAP;
            packed = (unsigned char)(id | (dir << 4));
            if (tryMove(spotxy, dest, packed)) {
            } else {
                playfield[spotxy] = packed; //remember the dir
            }
            continue;
        }
        #endif
        if (id == TILE_PATROL || id == TILE_SEEKER) {
            if (id == TILE_PATROL) {
                dir = (unsigned char)((playfield[spotxy] >> 4) & 3u);
                dest = (spotxy + dirDelta[dir]) & MAP_WRAP;
            } else { //seeker
                dir = seekerDir(spotxy);
                dest = (spotxy + dirDelta[dir]) & MAP_WRAP;
            }
            if(cellId(dest)!=TILE_BLANK && cellId(dest)!=TILE_PLAYER){ //COLLISION
                dir = randDir(); //pick a new dir
                dest = (spotxy + dirDelta[dir]) & MAP_WRAP;
            }
            packed = (unsigned char)(id | (dir << 4));
            if (cellId(dest) == TILE_PLAYER) {
                hurtPlayer();
                playfield[spotxy] = packed;
                // }else if(cellId(dest) == TILE_TREE){ //do people even notice this happening?? yup
                //     playfield[dest] = TILE_BOMB;
                //     playfield[spotxy] = packed;
            } else if (tryMove(spotxy, dest, packed)) {
            } else {
                playfield[spotxy] = packed; //remember the dir
            }
        } else if( id==TILE_BOMB ){
            dir=randDir();
            dest = (spotxy + dirDelta[dir]) & MAP_WRAP;
            packed = (unsigned char)(id | (dir << 4));
            if(!tryMove(spotxy, dest, packed)){
                playfield[spotxy]=packed;
            }
        }else if( id==TILE_PLAYER && spotxy!=playerxy
        #ifdef SIDEBYSIDE
        && spotxy!=playerxy2
        #endif
        ){ //other humans
            //see if there is something to shoot at if not then move
            if (!fireHolds && !bulletRange) {
                if(hurtDur){ //aggressive mode
                    char i;
                    char j;
                    for(j=0;j<3;j++){
                        for(i=0;i<DIRNUM;i++){
                            if(tileFlags[cellId((spotxy+(dirDelta[i]<<j)) & MAP_WRAP)] & TF_SHOOTABLE ) {
                                bulletxy = spotxy;
                                bulletDir = i;
                                bulletRange = BULLET_RANGE;
                                j=4;
                                break;        
                            }
                        }
                    }
                    continue;
                }else{
                    dir=(rng>>4) & 3;
                    if(tileFlags[cellId((spotxy + (dirDelta[dir]<<(whitener&1))) & MAP_WRAP)] & TF_SHOOTABLE ){
                        bulletxy = spotxy;
                        bulletDir = dir;
                        bulletRange = BULLET_RANGE;
                        continue;
                    }
                }
            }
            dir = seekerDir(spotxy);
            dest = (spotxy + dirDelta[dir]) & MAP_WRAP;
            packed = (unsigned char)(id | (dir << 4));
            if( tryMove(spotxy, dest, packed) ){
                spotxy=dest;
            }else{ 
                dir = randDir(); 
                dest = (spotxy + dirDelta[dir]) & MAP_WRAP;
                packed = (unsigned char)(id | (dir << 4));
                if(tryMove(spotxy, dest, packed)){
                    spotxy=dest;
                }
            }
            #ifdef SIDEBYSIDE
                // view2xy= (spotxy - VIEW_CEN) & MAP_WRAP;
            #endif
            packed = (unsigned char)(id | (dir << 4));
            playfield[spotxy]=packed;
        // }else if(steps&1){
        //     //skip some
        }else if( id==TILE_TREE){
            if(steps==3) { //very slow tree growth
                dir=randDir();
                dest = (spotxy + dirDelta[dir]) & MAP_WRAP;
                packed = (unsigned char)(id | (dir << 4));
                if((playfield[dest] & CELL_ID_FILTER)==TILE_BLANK) 
                    playfield[dest]=TILE_TREE; 
                playfield[spotxy]=packed;
            }else{
                #ifdef DIR_ANIMATION
                //Need to animation the tile
                playfield[spotxy] = (unsigned char)(id | (charBank << 4)); //PACKED
                
                #endif        
            }
        } else {
            #ifdef DIR_ANIMATION
            //Need to animation the tile
            playfield[spotxy] = (unsigned char)(id | (charBank << 4)); //PACKED
            
            #endif
        }
    }
    #ifdef DEBUG
    totSteps+=steps;
    #endif
}


/* Deterministic loc hash: ((x & 0xFF) * 37 + (x >> 8)) & 0xFF.
 * LCG-style (a=37, c=hi); 37=32+4+1 → shifts instead of a real mul. */
static unsigned char locRand(unsigned int x)
{
    unsigned char lo = (unsigned char)x;
    unsigned char hi = (unsigned char)(x >> 8);
    return (unsigned char)((lo << 5) + (lo << 2) + lo + hi);
}


#ifdef SIDEBYSIDE
static void movePlayer(void){
#else
static void movePlayer(void){
#endif
    // unsigned char key;
    // unsigned char pa;
    // unsigned char pb;
    unsigned char shooting;
    unsigned char upHeld;
    unsigned char downHeld;
    unsigned char leftHeld;
    unsigned char rightHeld;

    unsigned char hit;

    unsigned int dest;
    unsigned int hl;
    unsigned int old;


    #ifdef SIDEBYSIDE
        if(!playertwo){ //keyboard
            shooting = (unsigned char)(K_CONTROL());
            upHeld = (unsigned char)(K_W() );
            downHeld = (unsigned char)( K_X());
            leftHeld = (unsigned char)( K_A());
            rightHeld = (unsigned char)( K_D());
        }else{ //joystick
            shooting = (unsigned char)(JOY_BUTTON());
            upHeld = (unsigned char)(JOY_UP() );
            downHeld = (unsigned char)( JOY_DOWN());
            leftHeld = (unsigned char)( JOY_LEFT());
            rightHeld = (unsigned char)( JOY_RIGHT());
        }
    #else
        shooting = (unsigned char)(JOY_BUTTON() || K_CONTROL());
        upHeld = (unsigned char)(JOY_UP() || K_W());
        downHeld = (unsigned char)( JOY_DOWN() || K_X());
        leftHeld = (unsigned char)( JOY_LEFT() || K_A());
        rightHeld = (unsigned char)( JOY_RIGHT() || K_D());
    #endif



    hl = 0;
    if(shooting){
        if(fireHolds<MAX_BULLETS) fireHolds++;
    }else if(fireHolds>0){
        fireHolds >>= 2;
    }
    if (downHeld) {
        if (!shooting /*|| fireHolds>FIRES_BEFORE_MOVE*/) {
            hl = DOWNDELTA;
        }
        facing = DOWNDIR;
    }else if (upHeld) {
        facing = UPDIR;
        if (!shooting /*|| fireHolds>FIRES_BEFORE_MOVE*/) {
            hl = UPDELTA;
        }
    }else if (rightHeld) {
        if (!shooting /*|| fireHolds>FIRES_BEFORE_MOVE*/) {
            hl = RIGHTDELTA;
        }
        facing = RIGHTDIR;
    }else if (leftHeld) {
        facing = LEFTDIR;
        if (!shooting /*|| fireHolds>FIRES_BEFORE_MOVE*/) {
            hl = LEFTDELTA;
        }
    }
    //if( frame & 1) hl=0; //alternate walking
    if(hl){
        if(running<MAX_RUNNING) {
            running++;
            if(running==MAX_RUNNING) playBounce();
        }
    }else{
        if(running==MAX_RUNNING) playBounce2();
        running=0;
    }
    dest = (playerxy + hl) & MAP_WRAP;
    hit = cellId(dest);
    if (hl != 0 && !(tileFlags[hit] & TF_SOLID)) { 
        //move the player if hit object isn't solid
        old = playerxy;
        playerxy = dest;
        playfield[dest] = PACKED_PLAYER(); //PACKED
        playfield[old] = 0;
    }else{
        playfield[playerxy] = PACKED_PLAYER(); //PACKED
    }

    /* Regarding: Push boulder (TILE_BULLET) or another human (TILE_PLAYER).
    * Boulders are not TF_SOLID, so the walk-into-dest block above
    * already moves the hero onto the boulder cell; later IF-check below then slides
    * the boulder one step in facing — hero and boulder stay adjacent.
    * Other humans ARE TF_SOLID, so the hero does not enter their cell.
    * This block still kicks the human to dest+facing and blanks dest,
    * leaving a one-tile gap (P . H). Intentional: they flinch ahead
    * when bumped, unlike a boulder. dest!=playerxy avoids self-push.
    * Note: if the forward cell is not TF_SMOOSH, the fallback uses
    * `old`, which is only set when the non-solid walk path ran. */
    
    if (shooting && !bulletRange) {
        bulletxy = playerxy;
        bulletDir = facing;
        if(fireHolds==BULLET_RANGE + BULLET_RANGE){
            playEmptyClick();
        }else if( (fireHolds>>1)<BULLET_RANGE) {
            bulletRange = BULLET_RANGE-(fireHolds>>1);
        }else{
            if(!sfxDur){
                playClick2();
            }
        }
    }
    if( hit==TILE_BLANK){

    }else if (hit == TILE_PATROL || hit == TILE_SEEKER) {
        hurtPlayer();
        // syncView();
        return;
    }else if (hit == TILE_TREE) {
        //deterministic random
        unsigned char i;
        unsigned char r=locRand(dest);
        unsigned char bingo=TILE_COIN;  
        if( r < 25) { //jackpot
            playChirp();
            playfield[dest] = TILE_COIN;
            for(i=0;i<DIRNUM;i++){
                if((playfield[(dest+dirDelta[i]) & MAP_WRAP] & CELL_ID_FILTER)==TILE_BLANK) 
                    playfield[(dest+dirDelta[i]) & MAP_WRAP]=bingo;
            }
            return;
        }else if( r < 100) {
            playfield[dest] = TILE_COIN;    
        }else{
            playfield[dest] = TILE_BLANK;
        }
        playSeek();
        return;
    }else if (hit == TILE_COIN) { // coin is not solid so it is erased in one step
        addScore(1);
        playCoin();
        // syncView();
        return;
    }else if (hit == TILE_FIRE) {
        hurtPlayer();
        playfield[playerxy] = TILE_BLOOD;
        if (lives) {
            playerxy = playerStart[mapIndexOf()];
            playfield[playerxy] = PACKED_PLAYER();
        }
        // syncView();
        return;
    }else if (hit == TILE_BOMB) {
        hurtPlayer();
        // syncView();
        return;
    } else  if (hit == TILE_KEY && !hasKey) {
        hasKey = 1;
        playfield[dest] = 0;
        playCoin();
        drawHud();
        // syncView();
        return;
    } else if (hit == TILE_DOOR && hasKey) {
        hasKey = 0;
        playfield[dest] = 0;
        playCoin();
        drawHud();
        // syncView();
        return;
    } else  if (hit == TILE_SCROLL) {
        playfield[dest] = 0;
        addScore(1);
        playCoin();
        ++mapIndex;
        pendingLevel = 1;
        // syncView();
        return;
    }else if ( (hit==TILE_BULLET && !bulletRange) 
    #ifndef SIDEBYSIDE
    || (hit==TILE_PLAYER && dest!=playerxy)
    #endif
    ){
        if(hit==TILE_PLAYER) {
            playBounce2();
        }
        { //Boulder movement logic:
            unsigned int bdest;
            unsigned char bhit;
            bdest=(dest+dirDelta[facing]) & MAP_WRAP;
            bhit=cellId(bdest);
            if(tileFlags[bhit] & TF_SMOOSH){
                playfield[dest] = TILE_BLANK;
                playfield[bdest] = hit; //TILE_BULLET;
                if(bhit == TILE_SEEKER || bhit==TILE_PATROL || bhit==TILE_TREE || bhit==TILE_BOMB){
                    playCoin();
                    addScore(1);
                    if(bhit == TILE_SEEKER || bhit==TILE_PATROL) {
                        if(monsterCount) --monsterCount;
                        playKill();
                    }
                }
            }else{
                //let's see if we can place it behind the player
                bdest=old;
                bhit=cellId(bdest);
                if(tileFlags[bhit] & TF_SMOOSH){ //NOT DRY
                    playfield[dest] = TILE_BLANK;
                    playfield[bdest] = hit; //TILE_BULLET;
                    if(bhit == TILE_SEEKER || bhit==TILE_PATROL || bhit==TILE_TREE || bhit==TILE_BOMB){
                        playCoin();
                        addScore(1);
                        if(bhit == TILE_SEEKER || bhit==TILE_PATROL) {
                            if(monsterCount) --monsterCount;
                            playKill();
                        }
                    }
                }
            }
            playfield[playerxy]=PACKED_PLAYER();
        }
    }

    // syncView();
}
