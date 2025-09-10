# Flappy Bird – C++ / openFrameworks

A polished Flappy Bird clone rebuilt from scratch in **C++** using **openFrameworks**.  
Focus areas: **state-machine architecture**, **recursion-based collision detection**, **sprite-atlas UI**, **parallax rendering**, and **audio integration**.

> Built as a portfolio project to showcase software engineering skills.

---

## Features

- **State machine**: clean separation of `Start`, `Play`, `Pause`, and `Lose` screens  
- **Physics & tilt**: velocity-mapped bird rotation for smooth, natural feel  
- **Pipes**: randomized gap size/center with step-limited drift; scoring system  
- **Recursive collisions**: pipe hit-test implemented recursively  
- **Parallax rendering**: background scrolls slower than ground for depth effect  
- **Sprite-atlas UI**: score digits, banners, and medals drawn from spritesheet  
- **Audio**: wing, point, die, and bang SFX (multi-play where appropriate)  
- **Game Over polish**: slide-in banner, medals (Bronze → Platinum), and “NEW” record badge  
- **Portrait window** (720×1280) for a mobile-style experience  

---

## Quick Start

### Windows (Visual Studio / oF Project Generator)
1. Install [openFrameworks](https://openframeworks.cc/) (compatible version with your toolchain).  
2. Place this repo under `openFrameworks/apps/myApps/FlappyBird-Clone/`.  
3. Open with the project generator or Visual Studio solution.  
4. Build & run.

### Data files
- Spritesheet: `bin/data/images/spritesheet.png`  
- Audio: `bin/data/audio/{point.mp3, wing.mp3, die.mp3, bang.mp3}`  

---

## Controls

- **Space** → Flap  
- **Enter / Return** → Pause / Resume  
- **H** → Debug: Toggle hitbox/collision overlay  
- **P** → Debug: Add +5 points
  
---
