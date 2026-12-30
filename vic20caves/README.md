# VIC-20 Caves

I wrote **Caves** for the TI-85 graphing calculator in the late 1990s. This is my port of that collection of games to a Commodore VIC-20 with 32K RAM.

![Creepy Castle](img/castle.png)

## The game collection 

Different games tell different stories. Creepy Castle, pit dives, Star Trek-themed caves, and others all use the same rules with their own maps and tiles. Each prg file is standalone and requires no others.

![Explore the caves](img/caved2.png)

The story is different depending on which one you play. You seek out the scroll, while finding keys to unlock doors.

Each scroll loads the next map in the game and the quest continues. Extra lives at scores 50, 99, 150, 199, … (max 9). You can carry only one key at a time.

## This port

On a real machine you need 32K expansion. In VICE:

```text
xvic -memory all -autostart prg/CASTLE.prg
```

Built programs live in [`prg/`](prg/). A pack list with blurbs is [`prg/index.html`](prg/index.html).

![Dune Buggy](img/dunebuggy.png)

## Controls

It is best to use the joystick. If you want to use the keyboard: **W/A/X/D** move and **Ctrl** is fire. You can hold several keys at once, so you can walk while shooting or jumping. Press joystick fire or a key such as **RETURN** on the title to start. The help screen shows these controls as a hint.

Joystick works best as it allows for full control.

In two player mode (`*-P2.prg`), player 1 uses the keyboard on the left view and player 2 uses the joystick on the right view.

| Key / stick | Action |
|-------------|--------|
| **W** / up | Jump if grounded |
| **A** / left | Walk left |
| **D** / right | Walk right |
| **X** / down | Fall faster, or bounce high on a cloud |
| **Ctrl** / fire | Shoot (press while moving to keep moving, or while standing still to aim in place) |
| **H** | Hop to another level by entering its secret code |
| **P** | Pause; press P again to continue |
| **Q** | Ask to end the run; **Y** ends it and starts another, **N** keeps playing |

After a scroll, the next map loads on its own. After game over, a new run begins.

## Update history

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

## PRG files

Each `.prg` is one LVL pack compiled into a loadable VIC-20 program (`SYS 8192` after load). `build.bat CASTLE.LVL` writes `prg/CASTLE.prg`. `build-all.bat` builds every pack from `../clvl/*.LVL`.

| 1 player game | 2 player game | Description |
|---------------|---------------|-------------|
| [BLANK.prg](prg/BLANK.prg) | [BLANK-P2.prg](prg/BLANK-P2.prg) | Blank LVL |
| [BUGGY.prg](prg/BUGGY.prg) | [BUGGY-P2.prg](prg/BUGGY-P2.prg) | Dune Buggy — find the lost kids |
| [CASTLE.prg](prg/CASTLE.prg) | [CASTLE-P2.prg](prg/CASTLE-P2.prg) | Creepy Castle (Chris Busch) |
| [CAVED2.prg](prg/CAVED2.prg) | [CAVED2-P2.prg](prg/CAVED2-P2.prg) | Explore the caves |
| [CBLANK.prg](prg/CBLANK.prg) | [CBLANK-P2.prg](prg/CBLANK-P2.prg) | (blank pack) |
| [DEEP.prg](prg/DEEP.prg) | [DEEP-P2.prg](prg/DEEP-P2.prg) | Deep Caves |
| [ENTRPRZE.prg](prg/ENTRPRZE.prg) | [ENTRPRZE-P2.prg](prg/ENTRPRZE-P2.prg) | NCC 1701-D |
| [GRAVITY.prg](prg/GRAVITY.prg) | [GRAVITY-P2.prg](prg/GRAVITY-P2.prg) | Gravity Wins! |
| [MRDIG.prg](prg/MRDIG.prg) | [MRDIG-P2.prg](prg/MRDIG-P2.prg) | Mr Dig! |
| [PIT.prg](prg/PIT.prg) | [PIT-P2.prg](prg/PIT-P2.prg) | Dive into the pits |
| [PIT2.prg](prg/PIT2.prg) | [PIT2-P2.prg](prg/PIT2-P2.prg) | Pits, another layout |
| [STARTREK.prg](prg/STARTREK.prg) | [STARTREK-P2.prg](prg/STARTREK-P2.prg) | The Enterprizer |
| [STARTRK2.prg](prg/STARTRK2.prg) | [STARTRK2-P2.prg](prg/STARTRK2-P2.prg) | StarTrek2 (Nick Leskiw) |

![Mr Dig!](img/mrdig.png)

## Cool programming tricks

The 6502 has no multiply or divide, and cc65’s software `*` `/` `%` are slow. A lot of this port is about staying off those routines and not wasting RAM on structures the map already is.

### 1. Prime walk, no monster list

There is no array of monster objects as that wastes memory. Not to mention, many times move due to gravity.

The world is like a chess board, but if you scan across it and move a piece to the right, on the next step over, you'll see the same piece again. If handled in this manner, things move to the right or down would zip past.

This, every frame a cursor walks the 32×32 torus: `spotxy = (spotxy + stride) & 1023`. If that cell is a patrol, seeker, bomb, or other falling tile, it gets a turn. Spawned critters and map tiles are the same bytes, so one walk updates all of them.

But the trick is the stride  **239** is prime (and coprime with 1024, so it hits every cell). Remember a stride of 1 races along a row: things that walk *with* the cursor get extra turns and look faster going right than left. I scored every stride 1…1023 by how even the gaps are to the neighbor on the right, left, down, and up, and 239 was the most balanced. 

### 2. The playfield is the monster memory

As mentioned above, needed to save memory and CPU. Each of the 1024 cells is one byte. The **low nibble** is the tile class (blank, player, scroll, lava, patrol, seeker, …) via a flag table (`solid`, `shootable`, `falling`). Bits 4–5 are facing. No spawn flag, no parallel monster struct, no X/Y lists — when a seeker steps, we write `id | (dir << 4)` into the dest cell and blank the source. Killing any monster decrements `monsterCount`.

Packed maps are even tighter: two cells per byte, unpacked into that playfield at level start.

### 3. Linear-feedback shift registers for random

The first RNG was `x = x * 17 + 1`. On this CPU that multiply is a real cost, and it showed up in the player loop as it's a terrible random on the low bits. Both generators are now Galois LFSRs: shift right, and if the bit that fell off was 1, XOR a tap mask. The 8-bit taps are `$B4` (period 255) and the 16-bit taps are `$D008` (period 65535).  

### 4. No `*` `/` `%` on the hot path

Those operators are slow! So avoid them.
Wrapping the 1024-cell map is `& 1023`, not `% 1024`. A row is `<< 5` (times 32). Half the map for a seeker test is `< 512`. A random 512-wide spawn offset is `rand16() & 511`. Score on screen is packed BCD, so digits are nibbles — no divide by 10. Tile pictures are `base + (bank << 4) + (cell & 15)`. The every-frame path stays shifts and masks.

Original Caves © 1996 Chris Busch.
