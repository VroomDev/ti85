# VIC-20 Scrolls

I wrote **Scrolls** for the TI-85 graphing calculator in the late 1990s. This is my port of that game to a Commodore VIC-20 with 32K RAM.

## The game

Find the scroll of wisdom to advance to the next level while searching for keys to unlock doors avoiding or blasting monsters.

Different games in this collection tell different stories. PocMan, Jovian Lunacy, Spectre, Robot World, and others all use the same rules with their own maps and tiles. Each prg file is standalone, so only need one to play that specific game.

## This port

On a real machine you need 32K expansion. In VICE:

```text
xvic -memory all -autostart prg/POCMAN.prg
```

<a href="https://vroomdev.github.io/ti85/vic20scrolls/prg/index.html">Commodore VIC 20 ports of Scrolls</a>



## Controls

It is best to use the joystick. If you want to use the keyboard: **W/A/X/D** walk and **Ctrl** is fire. Press joystick fire or a key such as **RETURN** on the title to start.

Joystick works best as it allows for full control.

In two player mode (`*-P2.prg`), player 1 uses the keyboard on the left view and player 2 uses the joystick on the right view.

| Key / stick | Action |
|-------------|--------|
| **W** / up | Walk up |
| **A** / left | Walk left |
| **D** / right | Walk right |
| **X** / down | Walk down |
| **Ctrl** / fire | Shoot (you stand still while firing and can aim in any direction) |
| **H** | Hop to another level by entering its secret code |
| **P** | Pause; press P again to continue |
| **Q** | Ask to end the run; **Y** ends it and starts another, **N** keeps playing |

After a scroll, the next map loads on its own. After game over, a new run begins.

## Update history

**30 Dec 2026**
- Now with cooperative two player mode (two players at the same time).  Use `*-P2.prg` files.
- Each player gets a side-by-side view: player 1 on the keyboard and player 2 on the joystick. You share lives and keys, and each player has a separate score.
- New keyboard controls: **W** / **A** / **X** / **D** to walk and **Ctrl** to fire. You can hold several keys at once.
- Level hopping moved from **W** to **H**.
- **Q** now asks `Quit? y/n` before ending the run.

**23 Dec 2026**
- Smoother player movement.
- Better game balance from hours of play testing. More monsters on the early levels, and more of them chase you.

**19 Nov 2026**
- Pirates: merchant ships move around and try to avoid you.
- PocMan: the scroll wanders around.
- Diagonal joystick input now moves you in one direction only.

**17–18 Nov 2026**
- Faster game play and many fixes. Monsters are faster too.
- Shoot fire to put it out. It turns into a brick.
- Shorter shot range, and new sounds for searching trees and angering monsters.
- You start with 7 lives (up from 5) and stay invulnerable longer after a hit.
- Monsters already on the map now count toward the spawn limit.
- Difficulty retuned, with more bombs as you progress.
- The turbo speed boost after a long walk was removed.

**13 Nov 2026**
- Friends now shoot at nearby threats and fight harder right after you get hurt.

**12 Nov 2026**
- Trees hide loot that depends on where they stand: nothing, one coin, or a jackpot of coins.
- Trees slowly spread, and monsters leave them alone.
- Friends follow you, and you can bump them out of the way.
- Characters face the direction they're moving.
- Random events are less streaky.
- Improved Tomb, Pirates, and Jovian Lunacy.

**4 Nov 2026**
- Fixed backgrounds in some levels and made Tomb easier to play.
- Added missing keys in Aliens and Thief's Treasure.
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

**26 Sep 2026**
- Turbo mode: keep walking and you speed up.

**23–24 Sep 2026**
- Level warping moved from **S** to **W**, and the title screen mentions it.
- Ammo lasts longer while you hold fire and recharges faster when you let go.
- Caves and Scrolls now share one engine.
- Fixed wrong graphics in a few rare cases.

**22 Sep 2026**
- Each level shows a secret code. Press **S** and enter a code to warp back to that level.

**20 Sep 2026**
- Push boulders to shield friends or crush monsters. Boulders can't crush water or lava.
- Holding fire keeps you in place so you can aim.
- A click sound tells you when you're out of ammo.

**19 Sep 2026**
- First playable VIC-20 +32K port: joystick, square 11×11 overhead view, original LVL packs.
- Keyboard: **I** / **J** / **L** / **M** to walk, **Shift** to fire, and **P** to pause.
- Holding fire runs down your ammo. Shooting a patrolling monster makes it angry and it chases you.
- Picking up a tree gives you a coin, and monsters can turn trees into bombs.


## PRG files

Each `.prg` is one LVL pack compiled into a loadable VIC-20 program (`SYS 8192` after load). `build.bat` writes `prg/POCMAN.prg` from `../slvl/POCMAN.LVL`. `build-all.bat` builds every pack from `../slvl/*.LVL`.

| 1 player game | 2 player game | Description |
|---------------|---------------|-------------|
| [ALIENS.prg](prg/ALIENS.prg) | [ALIENS-P2.prg](prg/ALIENS-P2.prg) | Aliens v1.0 by MM |
| [BLANK.prg](prg/BLANK.prg) | [BLANK-P2.prg](prg/BLANK-P2.prg) | Blank LVL |
| [EXAMPLE.prg](prg/EXAMPLE.prg) | [EXAMPLE-P2.prg](prg/EXAMPLE-P2.prg) | Example LVL |
| [PIRATES.prg](prg/PIRATES.prg) | [PIRATES-P2.prg](prg/PIRATES-P2.prg) | Pirates for Scrolls |
| [POCMAN.prg](prg/POCMAN.prg) | [POCMAN-P2.prg](prg/POCMAN-P2.prg) | PocMan — Save your friend! |
| [RMAZE.prg](prg/RMAZE.prg) | [RMAZE-P2.prg](prg/RMAZE-P2.prg) | RMaze — Can you solve the mazes? |
| [ROBOTW.prg](prg/ROBOTW.prg) | [ROBOTW-P2.prg](prg/ROBOTW-P2.prg) | Robot World — Gotta get an A! |
| [SIMPLE.prg](prg/SIMPLE.prg) | [SIMPLE-P2.prg](prg/SIMPLE-P2.prg) | Simple LVL |
| [SLEVEL.prg](prg/SLEVEL.prg) | [SLEVEL-P2.prg](prg/SLEVEL-P2.prg) | Scroll Searching |
| [SPACE.prg](prg/SPACE.prg) | [SPACE-P2.prg](prg/SPACE-P2.prg) | Jovian Lunacy |
| [SPECTRE.prg](prg/SPECTRE.prg) | [SPECTRE-P2.prg](prg/SPECTRE-P2.prg) | Spectre (Larry Futhey) |
| [TBMAZE.prg](prg/TBMAZE.prg) | [TBMAZE-P2.prg](prg/TBMAZE-P2.prg) | RazorTB's Mazelvls |
| [TBMIND.prg](prg/TBMIND.prg) | [TBMIND-P2.prg](prg/TBMIND-P2.prg) | Mind levels |
| [THIEF.prg](prg/THIEF.prg) | [THIEF-P2.prg](prg/THIEF-P2.prg) | Thief's Treasure (Rob Linwood) |
| [TOMB.prg](prg/TOMB.prg) | [TOMB-P2.prg](prg/TOMB-P2.prg) | Tomb Archaeologist |
| [TUT.prg](prg/TUT.prg) | [TUT-P2.prg](prg/TUT-P2.prg) | King Tut |
| [WILD.prg](prg/WILD.prg) | [WILD-P2.prg](prg/WILD-P2.prg) | Wild World |

## Cool Gaming tricks

The game was too easy simply holding fire all the time.  Now you run out of ammo.

Original Scrolls © 1996 Chris Busch.
