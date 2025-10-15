# 2048 Game (C++ + Raylib)

A fully functional **2048** game implemented in **C++17** using the **Raylib graphics library**.  
Merge matching tiles to reach the **2048 tile** and win — all within a smooth, modern GUI interface.

---

## Objective

The goal of the game is simple:  
Slide numbered tiles on a **4×4 grid** to combine them and create a tile with the number **2048**.

---

## Features

✅ Dynamic 4×4 grid (configurable)  
✅ GUI-based gameplay using Raylib  
✅ Keyboard controls (WASD / Arrow keys)  
✅ Random tile spawning (2 or 4)  
✅ Score tracking and live updates  
✅ Game Over and Win detection  
✅ Restart option (press `R`)  
✅ Modular, reusable, and readable code  
✅ Follows functional programming principles  

---

## Installation & Setup

### Prerequisites

Make sure you have the following installed:

| Tool | Version | Install Command |
|------|----------|----------------|
| **g++** | ≥ 9.0 | Already included in Xcode Command Line Tools or install via `brew install gcc` |
| **Raylib** | ≥ 5.5 | `brew install raylib` (on macOS) |

---

### Clone the Repository

git clone https://github.com/<your-username>/2048-raylib.git
cd 2048-raylib

### Generate the file
g++ game.cpp -o game -std=c++17 \
-I/usr/local/opt/raylib/include \
-L/usr/local/opt/raylib/lib \
-lraylib -framework IOKit -framework Cocoa -framework OpenGL

### Run the Game
./game



