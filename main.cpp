#include <iostream>
#include <limits>
#include <cstdlib>
#include "TicTacToe.h"
#include "Snake.h"

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

#include "Colors.h"


void enableVirtualTerminalProcessing() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

int main() {
    enableVirtualTerminalProcessing();

    TicTacToe ticTacToe;
    Snake snake;

    bool running = true;
    while (running) {
        system("cls");
        std::cout << ANSI_CYAN << ANSI_BOLD << R"(
  __  __ _       _    ____                               
 |  \/  (_)_ __ (_)  / ___| __ _ _ __ ___   ___  ___ 
 | |\/| | | '_ \| | | |  _ / _` | '_ ` _ \ / _ \/ __|
 | |  | | | | | | | | |_| | (_| | | | | | |  __/\__ \
 |_|  |_|_|_| |_|_|  \____|\__,_|_| |_| |_|\___||___/
                                                     
)" << ANSI_RESET;

        std::cout << ANSI_MAGENTA << "==================================================" << ANSI_RESET << "\n";
        std::cout << "         " << ANSI_BOLD << "Welcome to the C++ Mini Game Hub!" << ANSI_RESET << "\n";
        std::cout << ANSI_MAGENTA << "==================================================" << ANSI_RESET << "\n\n";

        std::cout << "Please select a game to play:\n";
        std::cout << "1. " << ANSI_CYAN << "Tic Tac Toe" << ANSI_RESET << " (PvP or unbeatable AI)\n";
        std::cout << "2. " << ANSI_GREEN << "Snake Game" << ANSI_RESET << " (WASD controls, grow & survive)\n";
        std::cout << "3. " << ANSI_RED << "Exit Game Hub" << ANSI_RESET << "\n\n";
        std::cout << "Enter your choice (1-3): ";

        int choice;
        if (std::cin >> choice) {
            switch (choice) {
                case 1:
                    system("cls");
                    ticTacToe.play();
                    break;
                case 2:
                    system("cls");
                    snake.play();
                    break;
                case 3:
                    std::cout << "\n" << ANSI_YELLOW << "Thank you for playing! Goodbye!" << ANSI_RESET << "\n";
                    running = false;
                    break;
                default:
                    std::cout << ANSI_RED << "Invalid choice. Please select between 1 and 3." << ANSI_RESET << "\n";
                    Sleep(1500);
                    break;
            }
        } else {
            std::cout << ANSI_RED << "Invalid input. Please enter a number." << ANSI_RESET << "\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            Sleep(1500);
        }
    }

    return 0;
}
