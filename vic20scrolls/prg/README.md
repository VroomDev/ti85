# Scrolls VIC-20 levels

Commodore Vic-20 versions of SENGINE LVL packs

Scrolls was written for the TI-85 calculator. These `.prg` files are the same idea on a VIC-20 with 32K: one LVL pack (story, maps, and pictures) compiled with the Scrolls engine. Pick a pack in the list below. In VICE use `xvic -memory all`. Works on a real Vic-20 too!

## New: two player mode!

Every game now comes in a cooperative two player version. Pick a `-P2.prg` file to play together on side-by-side views. Player 1 uses the keyboard on the left and player 2 uses the joystick on the right. You share lives and keys, and each player has a separate score.

## Story

Because there can be many compiled games, the story can change from one file to the next. The best-known story is this:

You need to retrieve the scroll of wisdom while unlocking doors and evading monsters.

When you retrieve the Scroll of wisdom, you travel to another distant land and the quest continues.

## Tips

- You can only carry one key at a time. Use keys wisely.
- You start with 7 lives. Extra lives when your score hits 50, 99, 150, 199, ... (max 9 lives).
- Some walls are shootable and may reveal secret passages.
- Holding fire runs down your ammo. Let go to recharge.
- Shooting a patrolling monster makes it angry and it chases you. Shoot it again to finish it.
- Shoot fire to put it out. It turns into a brick.
- Push boulders to shield friends or crush monsters.
- Bump into trees to search them for coins. A few hide a jackpot.
- Protect your friends. If a monster touches one, you lose a life. Friends follow you and shoot back.
- Each game has a unique story.
- The world is very fertile with respawning.

## How to Play (keyboard and joystick)

In single player, keys and joystick may be used together. Walk with W/A/X/D and fire with Ctrl. Press joystick fire or a key such as RETURN at the title to start; hold time seeds the random numbers.

In two player mode, player 1 uses the keyboard and player 2 uses the joystick.

| Key / stick | Action |
|-------------|--------|
| W / joy up | walk up |
| A / joy left | walk left |
| D / joy right | walk right |
| X / joy down | walk down |
| Ctrl / fire | shoot (you stand still while firing and can aim in any direction) |
| Q | quit this run; press Y to confirm or N to keep playing |
| P | pause; press P again to continue |
| H | open the hop entry and type a secret code to jump to another level |

Each time a level starts, the screen shows `New Level! SCODE:` and a two-character code. Write that code down. Press H during play, then enter the code to hop back to that level later.

After a scroll the next map loads by itself. After game over, another run begins.

## Packs

Some packs include the original `.TXT` notes from [`../../slvl/`](../../slvl/).

| 1 player game | 2 player game | Description |
|---------------|---------------|-------------|
| [ALIENS.prg](ALIENS.prg) | [ALIENS-P2.prg](ALIENS-P2.prg) | Aliens v1.0 by MM — Scrolls LVL ([ALIENS.TXT](../../slvl/ALIENS.TXT)) |
| [BLANK.prg](BLANK.prg) | [BLANK-P2.prg](BLANK-P2.prg) | Blank — Blank LVL file — Your Name |
| [EXAMPLE.prg](EXAMPLE.prg) | [EXAMPLE-P2.prg](EXAMPLE-P2.prg) | Example LVL |
| [PIRATES.prg](PIRATES.prg) | [PIRATES-P2.prg](PIRATES-P2.prg) | Pirates for Scrolls — Chase down the merchant ships! |
| [POCMAN.prg](POCMAN.prg) | [POCMAN-P2.prg](POCMAN-P2.prg) | PocMan — Save your friend! Catch the wandering scroll. ([POCMAN.TXT](../../slvl/POCMAN.TXT)) |
| [RMAZE.prg](RMAZE.prg) | [RMAZE-P2.prg](RMAZE-P2.prg) | RMaze — Can you solve the mazes? |
| [ROBOTW.prg](ROBOTW.prg) | [ROBOTW-P2.prg](ROBOTW-P2.prg) | Robot World — Gotta get an A! ([ROBOTW.TXT](../../slvl/ROBOTW.TXT)) |
| [SIMPLE.prg](SIMPLE.prg) | [SIMPLE-P2.prg](SIMPLE-P2.prg) | Simple LVL file — Your Name |
| [SLEVEL.prg](SLEVEL.prg) | [SLEVEL-P2.prg](SLEVEL-P2.prg) | Scroll Searching — Can U beat 4 levels? |
| [SPACE.prg](SPACE.prg) | [SPACE-P2.prg](SPACE-P2.prg) | Jovian Lunacy — Jupiter awaits! ([SPACE.TXT](../../slvl/SPACE.TXT)) |
| [SPECTRE.prg](SPECTRE.prg) | [SPECTRE-P2.prg](SPECTRE-P2.prg) | Spectre — Larry Futhey ([SPECTRE.TXT](../../slvl/SPECTRE.TXT)) |
| [TBMAZE.prg](TBMAZE.prg) | [TBMAZE-P2.prg](TBMAZE-P2.prg) | RazorTB's Mazelvls — Tony Bennett ([TBLVL.TXT](../../slvl/TBLVL.TXT)) |
| [TBMIND.prg](TBMIND.prg) | [TBMIND-P2.prg](TBMIND-P2.prg) | Mind levels — Tony Bennett ([TBLVL.TXT](../../slvl/TBLVL.TXT)) |
| [THIEF.prg](THIEF.prg) | [THIEF-P2.prg](THIEF-P2.prg) | Thief's Treasure — Rob Linwood ([THIEF.TXT](../../slvl/THIEF.TXT)) |
| [TOMB.prg](TOMB.prg) | [TOMB-P2.prg](TOMB-P2.prg) | Tomb Archaeologist — Christopher Busch — Protect your friends! |
| [TUT.prg](TUT.prg) | [TUT-P2.prg](TUT-P2.prg) | King Tut — You must find him. |
| [WILD.prg](WILD.prg) | [WILD-P2.prg](WILD-P2.prg) | Wild World |

![Pirates for Scrolls](../img/pirates.png)

![PocMan](../img/pocmon.png)

![Robot World](../img/robotworld.png)

![Jovian Lunacy](../img/space.png)

![King Tut](../img/tut.png)

## Update history

<details>
<summary>Show update history</summary>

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

</details>
