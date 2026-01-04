# Console Snake Game in C 🐍

A classic Snake game implemented in C, running in the console.  
This project demonstrates:

- C programming skills  
- Working with arrays, structs, and enums  
- Real-time input handling using `conio.h`  
- File handling for high scores  
- Randomization and game logic  

---

# 🎮 Gameplay

- Move the snake using *W (up), A (left), S (down), D (right)*  
- Eat food (`O`) to grow and score points  
- Avoid colliding with walls (`#`) or yourself (`@`)  
- The game ends when you collide with walls or yourself  
- Your score is stored in `Highscore.txt`  

---

## ⚡ Features

- Dynamic snake growth and speed increase  
- Randomly spawning food  
- Persistent high scores stored in a file  
- Start, Instructions, High Score, Quit menu  
- Automatic game over and win detection  

---

# 🖥 Compilation & Running

# Windows (with GCC)
```bash
gcc snake.c -o snake.exe
snake.exe
