# C++ Mini Game Hub 🎮

A premium, interactive, console-based game hub written in C++ that hosts two classic games: **Tic Tac Toe** and **Snake Game**. Designed to showcase clean object-oriented architecture, algorithms, and dynamic terminal rendering.

---

## 🚀 Features

### 1. Tic Tac Toe ❌⭕
- **Player vs Player (PvP)**: Play locally with a friend on a single computer.
- **Player vs AI (PvAI)**: Challenge an unbeatable AI driven by the **Minimax Algorithm** (supports optimal search and difficulty adaptation).
- **Dynamic Board**: Styled board with automatic symbol highlight, input validation, and score results.

### 2. Snake Game 🐍
- **Flicker-Free Rendering**: Uses Top-Left ANSI cursor resetting rather than screen clearing (`system("cls")`) to eliminate screen stuttering.
- **Difficulty Selection**: Play on **Easy**, **Medium**, or **Hard** modes to adjust tick speed.
- **Real-Time Input**: Employs non-blocking buffer polling using `<conio.h>` for fluid, responsive WASD controls.
- **Classic Loop**: Food placement, tail growth tracking, and self/wall collision detection.

---

## 🛠️ Compilation & Installation

Ensure you have a C++ compiler (like `g++`) installed on your system.

1. **Clone the repository**:
   ```bash
   git clone https://github.com/coderXaman/Mini-Game-Project-Tic-Tac-Toe-Snake-Game-.git
   cd Mini-Game-Project-Tic-Tac-Toe-Snake-Game-
   ```

2. **Compile the source files**:
   ```bash
   g++ -O3 main.cpp TicTacToe.cpp Snake.cpp -o MiniGameHub.exe
   ```

3. **Run the application**:
   ```bash
   ./MiniGameHub.exe
   ```

---

## 🎮 Controls

### Tic Tac Toe
- Select game mode/symbol using number keys.
- Enter row and column numbers separated by a space (e.g. `2 2` to place on center square).

### Snake Game
- **W**: Move Up
- **A**: Move Left
- **S**: Move Down
- **D**: Move Right
- **X**: Exit game loop

---

## 📂 Project Structure

- `main.cpp`: Central game hub menu loop and terminal config.
- `TicTacToe.h` & `TicTacToe.cpp`: Class, rules, and minimax AI solver.
- `Snake.h` & `Snake.cpp`: Class, rendering loop, and input handlers.
- `Colors.h`: ANSI escapes for clean styling.

