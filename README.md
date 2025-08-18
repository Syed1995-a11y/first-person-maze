# 🎮 First-Person Maze Game (C++)

## 🌍 Project Overview
A text-based maze exploration game written in **C++**.  
The program generates a random maze using **DFS backtracking** and allows the player to navigate from **Start (S)** to **Exit (E)**.  
The player moves with **W/A/S/D** keys, avoiding walls (`#`), and wins when they reach the exit.  

This is a **console-based version** (no graphics yet) and can later be extended with **SDL2/OpenGL** for 3D rendering.

---

## ✨ Features
- Random maze generation (different layout each run)  
- Start (`S`), Exit (`E`), and Player (`P`)  
- Player controls: **W/A/S/D** (then Enter)  
- Collision detection with walls (`#`)  
- Simple win condition: reach Exit (`E`)  
- Quit anytime with **Q**

---

## 🛠️ Technologies Used
- C++ (C++11 and above)  
- Standard Library (no external dependencies)  
- Optional future expansion with SDL2/OpenGL  

---

## 📂 Project Structure
first-person-maze/
├── src/
│ └── main.cpp # Maze generator + player movement
├── docs/ # Design notes, flow diagrams
├── assets/ # Placeholder for textures, sounds (future use)
└── README.md # Project documentation

