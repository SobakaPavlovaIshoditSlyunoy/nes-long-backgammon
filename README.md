# Long Backgammon v2.0 (Русские длинные нарды) — NES / Dendy Homebrew

<p align="center">
  <img src="cover.png" width="500" alt="Cover">
</p>

Authentic Russian Long Backgammon written in C (cc65 + neslib) for the Nintendo Entertainment System / Dendy (NROM-256).  
Tested on real handheld hardware (Anbernic RG35XX / GarlicOS) and desktop emulators (OpenEmu, Mesen, FCEUX).

## Screenshots

| Title Screen | Gameplay (Demo Mode) | Options Menu |
| :---: | :---: | :---: |
| ![Title Screen](screen1.png) | ![Gameplay](screen2.png) | ![Options Menu](screen3.png) |

## What is New in v2.0

* Upgraded 3D Pixel Art: Textured natural wood grain, inner bevel shadows, carved 3D checkers with engraved rings, inlaid points, and a decorative title crest.
* Physical Checker Trays & Race Gauge: Borne-off checkers stack side-view inside the center bar slots, paired with a live Race Lead Gauge.
* 6 Visual Themes (`Options -> Theme`): Classic Oak, Dark Ebony, Royal Walnut, Caspian Sea, Soviet Retro, and Game Boy DMG.
* 3 Background Music Tracks (`Options -> Music`): Chill Groove, Eastern Night, Casino Jazz (or Off), plus tactile wooden APU sound effects.
* Smooth Animations: White bone dice for both players (up to 4 dice on doubles), 15-frame dice roll animation, screen shake on 5-5 and 6-6 doubles, and smooth checker sliding.

## Game Rules & Features

* Game Modes: 1P vs CPU (Easy, Normal, Hard + Fast CPU speed toggle), 2 Players (Pass and Play), and Arcade Attract/Demo Mode (CPU vs CPU after 22 seconds idle).
* Official Russian Long Backgammon Rules: Counter-clockwise movement from the Head (24 to 1), no hitting, Head rule (max 1 per turn, or 2 on opening 6-6, 4-4, 3-3), Prime rule (no 6-checker block in front of opponent), and one-click multi-die combo moves.
* Tournament Scoring: Official Oin (+1 pt), Mars (+2 pts), and Koks (+3 pts) in 1, 3, or 5 pt matches, plus a Session Stats tracker.

## Controls

* D-Pad: Move cursor / Navigate menus
* A: Roll dice / Select checker / Confirm move
* B: Cancel checker selection / Back
* Select: Undo current turn moves
* Start: Open Pause Menu

## Download & Handheld Setup (GarlicOS / OnionOS)

1. Go to the Releases page and download Long_Backgammon_NES_v2.0.zip.
2. Extract Long Backgammon.nes and the Imgs/ folder into your Roms/FC/ directory on the SD card.

## Building from Source

Requires cc65 and Python 3:

python3 make_chr.py && ./compile.sh
