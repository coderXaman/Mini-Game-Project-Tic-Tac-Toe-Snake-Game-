#include "Snake.h"
#include <iostream>
#include <limits>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <windows.h>

#include "Colors.h"


Snake::Snake() {
    highScore = 0;
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
}

void Snake::spawnFruit() {
    while (true) {
        fruitX = std::rand() % width;
        fruitY = std::rand() % height;
        
        // Ensure fruit does not spawn on the snake's head
        if (fruitX == x && fruitY == y) continue;
        
        // Ensure fruit does not spawn on the snake's body
        bool onBody = false;
        for (int i = 0; i < nTail; ++i) {
            if (tailX[i] == fruitX && tailY[i] == fruitY) {
                onBody = true;
                break;
            }
        }
        if (!onBody) break;
    }
}

void Snake::setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    nTail = 0;
    tailX.clear();
    tailY.clear();
    score = 0;
    spawnFruit();
}

void Snake::draw() const {
    // Reposition console cursor to top-left to avoid screen flickering
    std::cout << "\033[H";

    // Header info
    std::cout << ANSI_BOLD << ANSI_CYAN << "      S N A K E   G A M E      " << ANSI_RESET << "\n";
    std::cout << "Score: " << ANSI_GREEN << score << ANSI_RESET << "   High Score: " << ANSI_YELLOW << highScore << ANSI_RESET << "     \n";
    
    // Top border
    std::cout << ANSI_MAGENTA;
    for (int i = 0; i < width + 2; i++) std::cout << "█";
    std::cout << ANSI_RESET << "\n";

    // Play grid
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (j == 0) {
                std::cout << ANSI_MAGENTA << "█" << ANSI_RESET; // Left wall
            }

            if (i == y && j == x) {
                std::cout << ANSI_GREEN << ANSI_BOLD << "O" << ANSI_RESET; // Snake head
            } else if (i == fruitY && j == fruitX) {
                std::cout << ANSI_RED << ANSI_BOLD << "♥" << ANSI_RESET; // Food
            } else {
                bool printTail = false;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        std::cout << ANSI_GREEN << "o" << ANSI_RESET; // Snake body
                        printTail = true;
                        break;
                    }
                }
                if (!printTail) {
                    std::cout << " "; // Empty cell
                }
            }

            if (j == width - 1) {
                std::cout << ANSI_MAGENTA << "█" << ANSI_RESET; // Right wall
            }
        }
        std::cout << "\n";
    }

    // Bottom border
    std::cout << ANSI_MAGENTA;
    for (int i = 0; i < width + 2; i++) std::cout << "█";
    std::cout << ANSI_RESET << "\n";

    // Instructions
    std::cout << "\033[2mControls: W(Up), A(Left), S(Down), D(Right) | X(Exit)\033[0m   \n";
}

void Snake::handleInput() {
    if (_kbhit()) {
        char key = _getch();
        switch (key) {
            case 'a':
            case 'A':
                if (dir != RIGHT || nTail == 0) dir = LEFT;
                break;
            case 'd':
            case 'D':
                if (dir != LEFT || nTail == 0) dir = RIGHT;
                break;
            case 'w':
            case 'W':
                if (dir != DOWN || nTail == 0) dir = UP;
                break;
            case 's':
            case 'S':
                if (dir != UP || nTail == 0) dir = DOWN;
                break;
            case 'x':
            case 'X':
                gameOver = true;
                break;
        }
    }
}

void Snake::updateLogic() {
    if (dir == STOP) return;

    // Save previous positions
    int prevX = x;
    int prevY = y;
    
    // Move body
    if (nTail > 0) {
        // Shift tail elements
        tailX.insert(tailX.begin(), prevX);
        tailY.insert(tailY.begin(), prevY);
        
        tailX.resize(nTail);
        tailY.resize(nTail);
    }

    // Move head
    switch (dir) {
        case LEFT:  x--; break;
        case RIGHT: x++; break;
        case UP:    y--; break;
        case DOWN:  y++; break;
        default: break;
    }

    // Collision detection with walls
    if (x < 0 || x >= width || y < 0 || y >= height) {
        gameOver = true;
    }

    // Collision detection with tail
    for (int i = 0; i < nTail; i++) {
        if (tailX[i] == x && tailY[i] == y) {
            gameOver = true;
        }
    }

    // Check if snake eats fruit
    if (x == fruitX && y == fruitY) {
        score += 10;
        if (score > highScore) {
            highScore = score;
        }
        nTail++;
        // Initialize the new tail segment at head position temporarily
        tailX.push_back(prevX);
        tailY.push_back(prevY);
        spawnFruit();
    }
}

void Snake::play() {
    bool playing = true;
    while (playing) {
        // Clear screen and prompt for difficulty
        system("cls");
        std::cout << ANSI_MAGENTA << "========================================" << ANSI_RESET << "\n";
        std::cout << "        " << ANSI_BOLD << ANSI_GREEN << "SNAKE GAME - DIFFICULTY" << ANSI_RESET << "\n";
        std::cout << ANSI_MAGENTA << "========================================" << ANSI_RESET << "\n";
        std::cout << "1. Easy\n";
        std::cout << "2. Medium\n";
        std::cout << "3. Hard\n";
        std::cout << "Select difficulty (1-3): ";
        
        int diffChoice;
        while (true) {
            if (std::cin >> diffChoice && (diffChoice >= 1 && diffChoice <= 3)) {
                break;
            }
            std::cout << ANSI_RED << "Invalid choice. Please enter 1, 2, or 3: " << ANSI_RESET;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        switch (diffChoice) {
            case 1: speedMs = 150; break;
            case 2: speedMs = 100; break;
            case 3: speedMs = 50;  break;
        }

        // Initialize state
        setup();
        
        // Hide terminal cursor for dynamic draw stability
        std::cout << "\033[?25l";
        system("cls");

        // Game Loop
        while (!gameOver) {
            draw();
            handleInput();
            updateLogic();
            Sleep(speedMs);
        }

        // Show terminal cursor again
        std::cout << "\033[?25h";

        // Game Over screen
        std::cout << "\n" << ANSI_RED << ANSI_BOLD << "💥 GAME OVER!" << ANSI_RESET << "\n";
        std::cout << "Final Score: " << ANSI_GREEN << score << ANSI_RESET << "\n";
        std::cout << "High Score: " << ANSI_YELLOW << highScore << ANSI_RESET << "\n\n";

        std::cout << "Would you like to play Snake again? (y/n): ";
        char replayChoice;
        while (true) {
            if (std::cin >> replayChoice && (replayChoice == 'y' || replayChoice == 'Y' || replayChoice == 'n' || replayChoice == 'N')) {
                break;
            }
            std::cout << ANSI_RED << "Invalid option. Enter 'y' for yes or 'n' for no: " << ANSI_RESET;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        if (replayChoice == 'n' || replayChoice == 'N') {
            playing = false;
        }
    }
}
