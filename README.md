# 🎲 Long Backgammon (Русские длинные нарды) — NES / Dendy Homebrew  
   
<p align="center">  
  <img src="cover.png" alt="Long Backgammon NES Cover" width="340">  
</p>  
   
**Long Backgammon** is an authentic homebrew implementation of **Russian Long Backgammon (Русские длинные нарды)** written in C (`cc65` + `neslib`) for the Nintendo Entertainment System / Dendy (NROM-256).  
   
Tested on real handheld hardware (**Anbernic RG35XX / GarlicOS**) and desktop emulators (**OpenEmu, Mesen, FCEUX**).  
   
---  
   
## ✨ Features / Особенности  
   
- **Game Modes:** `1P vs CPU` (heuristic AI) and `2 Players` (Pass & Play on a single device).  
- **Opening Roll-Off:** Automatic dice roll-off at the start of each match to decide who goes first.  
- **Authentic Russian Long Backgammon Rules:**  
  - Counter-clockwise movement from the Head (`24 → 1`).  
  - No hitting opponent checkers.  
  - **Head Rule:** Maximum 1 checker from the head per turn (or 2 on the opening turn with `6-6`, `4-4`, or `3-3` doubles).  
  - **Prime Rule:** Prohibits building a 6-checker block in front of an opponent's checker when no opponent checkers are ahead.  
  - **One-Click Multi-Die Combos:** Move a single checker by the combined sum of 2, 3, or 4 dice in one action when intermediate points are open.  
- **Zero-Flicker VBlank HUD:** Live Pip Count & Borne-Off tracker (`W:360 OUT:00` / `B:360 OUT:00`), stacked checker counters (`6–15`), and a Pause Menu (`Start`).  
- **Tactile Wooden APU Audio:** Custom low-end triangle & short noise envelope sound effects mimicking real wood and dice.  
   
---  
   
## 🎮 Controls / Управление  
   
| Button | Action |  
| :--- | :--- |  
| **D-Pad** | Move cursor between valid checkers or destination points / Навигация по меню |  
| **A** | Roll dice / Select checker / Confirm move |  
| **B** | Cancel checker selection / Отмена выбора |  
| **Start** | Open Pause Menu (`Resume` / `Restart` / `Main Menu`) |  
   
---  
   
## 📥 Download & Handheld Setup (GarlicOS / OnionOS)  
   
1. Go to the **[Releases](../../releases)** page and download `Long_Backgammon_NES_v1.0.zip`.  
2. Extract `Long Backgammon.nes` and the `Imgs/` folder into your `Roms/FC/` directory on the SD card.  
   
---  
   
## 🛠️ Building from Source  
   
Requires `cc65` and `Python 3`:  
   
```bash  
python3 make_chr.py  
./compile.sh  
```  
