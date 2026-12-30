# Caves VIC-20 levels

Commodore Vic-20 versions of CENGINE LVL packs

Caves was written for the TI-85 calculator. These `.prg` files are the same idea on a VIC-20 with 32K: one LVL pack (story, maps, and pictures) compiled with the Caves engine. Pick a pack in the list below. In VICE use `xvic -memory all`. Works on a real Vic-20 too!

## New: two player mode!

Every game now comes in a cooperative two player version. Pick a `-P2.prg` file to play together on side-by-side views. Player 1 uses the keyboard on the left and player 2 uses the joystick on the right. You share lives and keys, and each player has a separate score.

## Story

Because there can be many LVL packs, the story can change from one file to the next. The best-known story is this:

You need to retrieve the artifact of wisdom from a deep secret world. At your disposal is a pellet gun and strong jumping legs.

Beware: monsters will hurt you if they find you. If they do not get you, the fire will burn you.

When you retrieve the artifact (the scroll), you travel to another land and the quest continues.

## Tips

- You can only carry one key at a time. Use keys wisely.
- You start with 7 lives. Extra lives when your score hits 50, 99, 150, 199, ... (max 9 lives).
- Some walls are shootable and may reveal secret passages. Look for a brick with one pixel out of place.
- Stomp monsters (and bombs) by landing on them.
- Stand on a cloud and press Down to bounce high.
- Press fire while standing still to aim in place, or while moving to keep walking and jumping.

## How to Play (keyboard and joystick)

In single player, keys and joystick may be used together. Move with W/A/X/D and fire with Ctrl. You can hold several keys at once, so you can walk while shooting or jumping. Press joystick fire or a key such as RETURN at the title to start; hold time seeds the random numbers.

In two player mode, player 1 uses the keyboard and player 2 uses the joystick.

| Key / stick | Action |
|-------------|--------|
| W / joy up | jump if grounded |
| A / joy left | walk left |
| D / joy right | walk right |
| X / joy down | fall faster, or bounce high on a cloud |
| Ctrl / fire | shoot (press while moving to keep moving, or while standing still to aim in place) |
| Q | quit this run; press Y to confirm or N to keep playing |
| P | pause; press P again to continue |
| H | open the hop entry and type a secret code to jump to another level |

Each time a level starts, the screen shows `New Level! SCODE:` and a two-character code. Write that code down. Press H during play, then enter the code to hop back to that level later.

There is no overview map. After a scroll the next map loads by itself. After game over, another run begins.

## Packs

| 1 player game | 2 player game | Description |
|---------------|---------------|-------------|
| [BLANK.prg](BLANK.prg) | [BLANK-P2.prg](BLANK-P2.prg) | Blank — Blank LVL file — Your Name |
| [BUGGY.prg](BUGGY.prg) | [BUGGY-P2.prg](BUGGY-P2.prg) | DBuggy LVL — Dune Buggy - CB — Find the lost kids! |
| [CASTLE.prg](CASTLE.prg) | [CASTLE-P2.prg](CASTLE-P2.prg) | Castle LVL — Creepy Castle — Chris Busch (c)2024 |
| [CAVED2.prg](CAVED2.prg) | [CAVED2-P2.prg](CAVED2-P2.prg) | Caved! LVL — Explore the Caves — to find glory! |
| [CBLANK.prg](CBLANK.prg) | [CBLANK-P2.prg](CBLANK-P2.prg) | (blank pack) |
| [DEEP.prg](DEEP.prg) | [DEEP-P2.prg](DEEP-P2.prg) | Deep LVL — DEEP Caves v2 - CB |
| [ENTRPRZE.prg](ENTRPRZE.prg) | [ENTRPRZE-P2.prg](ENTRPRZE-P2.prg) | EntrPrze LVL — NCC 1701-D (4 Levels) — Caves LVL - C Busch |
| [GRAVITY.prg](GRAVITY.prg) | [GRAVITY-P2.prg](GRAVITY-P2.prg) | Blank — Gravity Wins! — Chris Busch |
| [MRDIG.prg](MRDIG.prg) | [MRDIG-P2.prg](MRDIG-P2.prg) | Mr Dig! LVL — Mr Dig! - Can you dig your way out? |
| [PIT.prg](PIT.prg) | [PIT-P2.prg](PIT-P2.prg) | Pit LVL — Dive into the pits! — Fortune awaits! |
| [PIT2.prg](PIT2.prg) | [PIT2-P2.prg](PIT2-P2.prg) | Pit LVL — Dive into the pits! — Fortune awaits! |
| [STARTREK.prg](STARTREK.prg) | [STARTREK-P2.prg](STARTREK-P2.prg) | StarTrek LVL — The Enterprizer! — d5w@aegis.nitco.com |
| [STARTRK2.prg](STARTRK2.prg) | [STARTRK2-P2.prg](STARTRK2-P2.prg) | StarTrk2 LVL — StarTrek2-Nick Leskiw — d5w@mail.nitco.com |

![Dune Buggy](../img/dunebuggy.png)

![Creepy Castle](../img/castle.png)

![Explore the Caves](../img/caved2.png)

![Mr Dig!](../img/mrdig.png)

## Update history

<details>
<summary>Show update history</summary>

**30 Dec 2026**
- Now with cooperative two player mode (two players at the same time).  Use `*-P2.prg` files.
- Each player gets a side-by-side view: player 1 on the keyboard and player 2 on the joystick. You share lives and keys, and each player has a separate score.
- New keyboard controls: **W** / **A** / **X** / **D** to move and **Ctrl** to fire. You can hold several keys at once.
- Level hopping moved from **W** to **H**.
- **Q** now asks `Quit? y/n` before ending the run.

**23 Dec 2026**
- Smoother player movement and faster bullets.
- Better game balance from hours of play testing. More monsters on the early levels, and more of them chase you.
- Destroying a bomb no longer drops a replacement somewhere else on the map.

**17–18 Nov 2026**
- Faster game play and many fixes. Monsters are faster too.
- You start with 7 lives (up from 5) and stay invulnerable longer after a hit.
- Monsters already on the map now count toward the spawn limit.
- Difficulty retuned, with more bombs as you progress.
- Coins, doors, and other background objects fall more slowly.

**15 Nov 2026**
- Reworked the first Creepy Castle level.

**12 Nov 2026**
- Random events are less streaky.

**4 Nov 2026**
- Shootable bricks that reuse the solid brick picture now differ by one pixel.

**2 Nov 2026**
- More balanced random directions and spawn placement.

**1 Nov 2026**
- Fixed the key icon staying on the status line after you use the key.
- Help appears only before a game starts, and its pictures animate.

**28 Oct 2026**
- New help screen that explains the game with its own pictures.
- The intro shows an animated preview of the map and keeps your last score on screen.
- Faster screen drawing and no more flicker on the status line.

**27 Sep 2026**
- Fixed Creepy Castle levels.

**23–24 Sep 2026**
- Press **W** and enter the secret code shown at the start of a level to warp back to it.
- Extra lives now also come at 99, 199, and so on.
- Caves and Scrolls now share one engine.
- Fixed wrong graphics in a few rare cases.

**22 Sep 2026**
- The skull in Creepy Castle is animated.

**20 Sep 2026**
- Press fire while standing still to aim in place. Press it while moving to keep walking and jumping.
- The view is slightly wider at 13×8, and the build version is shown on screen.

**18 Sep 2026**
- You can keep walking and jumping while you hold fire (Shift / joystick fire).
- Jump while shooting is less sticky.
- Dune Buggy: a short map row was dropping a whole cave; that pack now has all eight levels.
- The other packs in the list are in `prg/` and play the same way.

**17 Sep 2026**
- Keyboard chords: **Shift** fire, **C=** jump, **M** / **,** / **.** to walk (the VIC only sees one letter key at a time).
- Bottom row hint: `Joy or Shift C= M,.`
- Pause with **P**; **P** again to continue.
- Monster turns feel even; they no longer zip when they walk with the scan.

**16 Sep 2026**
- Touching a pack of monsters does not chew through lives as fast (brief invuln, purple flash).
- No constant chirp; you hear coins, hits, and kills.
- Play is smoother.

**15 Sep 2026**
- Early playable VIC-20 +32K port: joystick, 12×8 view, original LVL packs.

</details>
