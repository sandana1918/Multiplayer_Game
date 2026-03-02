# 🎮 SFML Game Suite – Car Shooting + Snake Game

A C++ desktop game suite built using **SFML (Simple and Fast Multimedia Library)** featuring:

- 🔐 Login & Registration System (File-based authentication)
- 🚗 Car Shooting Game (PvP & PvC modes)
- 🐍 Snake Game with dynamic difficulty
- 🤖 Basic AI-controlled opponents
- 🎨 Custom rendering, UI text, and game states

---

## 📌 Features

### 🔐 Authentication System
- User Registration
- Login validation
- Credentials stored in `users.txt`
- Username uniqueness check
- Password masking during input

---

### 🚗 Car Shooting Game

#### Game Modes
- Player vs Player (up to 4 players)
- Player vs Computer (AI-controlled opponents)

#### Mechanics
- Multi-direction movement
- Real-time shooting system
- Bullet collision detection
- Winner detection system
- Gradient background rendering
- Live “YOU” player indicator
- Game Over screen with winner display

#### Controls

**Player 1 (Blue)**
- Move: W A S D
- Shoot: Space

**Player 2 (Red)**
- Move: Arrow Keys
- Shoot: Enter

**Player 3 (Green)**
- Move: I J K L
- Shoot: Right Shift

**Player 4 (Yellow)**
- Move: T F G H
- Shoot: Y

---

### 🤖 AI System (Player vs Computer Mode)

- Randomized movement pattern
- Direction changes every 1 second
- Automatic shooting every 1 second
- Screen boundary collision reversal
- Independent movement clocks per AI

---

### 🐍 Snake Game

#### Features
- Grid-based movement
- Increasing difficulty (speed increases)
- Score tracking
- Gradient-style background
- Collision detection:
  - Wall collision
  - Self collision
- Restart option after Game Over

#### Controls
- Arrow Keys to move
- R to Restart after Game Over

---

---

## 🧠 Architecture Overview

### Player Class (Player.h)

Handles:
- Car rendering (body, roof, wheels, lights)
- Movement system
- Shooting mechanism
- Bullet management
- Collision detection compatibility

### Game Systems

| Component | Responsibility |
|-----------|---------------|
| loginScreen() | Authentication UI & validation |
| runCarShootingGame() | Main car game loop |
| runSnakeGame() | Snake game loop |
| computerMoveAndShoot() | AI logic |
| checkCollision() | Bullet-player collision |

---

## 🛠️ Technologies Used

- C++
- SFML Graphics Module
- File I/O (fstream)
- OOP Principles
- Game Loop Architecture
- Event Handling
- Real-time Rendering

---

## ⚙️ Installation & Setup

### 1️⃣ Install SFML

Download from:
https://www.sfml-dev.org/download.php

Make sure to:
- Add SFML include directories
- Link required SFML libraries:
  - sfml-graphics
  - sfml-window
  - sfml-system

---

### 2️⃣ Required Files

Place the following in the same directory:

- `arial.ttf` (font file)
- `users.txt` (optional, auto-created if missing)

---

### 3️⃣ Compile (Example using g++)

```bash
g++ Main.cpp -o game -lsfml-graphics -lsfml-window -lsfml-system
