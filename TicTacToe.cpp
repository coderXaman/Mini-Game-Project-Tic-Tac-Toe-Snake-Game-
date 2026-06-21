#include "TicTacToe.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

#include "Colors.h"


TicTacToe::TicTacToe() {
    // Enable ANSI escape sequences in Windows Console if possible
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
    resetBoard();
}

void TicTacToe::resetBoard() {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            board[i][j] = ' ';
        }
    }
    currentPlayer = 'X';
    vsAI = false;
    humanSymbol = 'X';
    aiSymbol = 'O';
}

void TicTacToe::displayBoard() const {
    // Beautiful dynamic board display with coordinates and color coding
    std::cout << "\n     " << ANSI_BOLD << "1     2     3" << ANSI_RESET << "\n";
    std::cout << "  " << ANSI_BLUE << "┌─────┬─────┬─────┐" << ANSI_RESET << "\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << ANSI_BOLD << (i + 1) << ANSI_RESET << " " << ANSI_BLUE << "│" << ANSI_RESET;
        for (int j = 0; j < 3; ++j) {
            char cell = board[i][j];
            if (cell == 'X') {
                std::cout << "  " << ANSI_CYAN << cell << ANSI_RESET << "  " << ANSI_BLUE << "│" << ANSI_RESET;
            } else if (cell == 'O') {
                std::cout << "  " << ANSI_YELLOW << cell << ANSI_RESET << "  " << ANSI_BLUE << "│" << ANSI_RESET;
            } else {
                // Show slot number faintly for convenience
                std::cout << "  \033[2m.\033[0m  " << ANSI_BLUE << "│" << ANSI_RESET;
            }
        }
        std::cout << "\n";
        if (i < 2) {
            std::cout << "  " << ANSI_BLUE << "├─────┼─────┼─────┤" << ANSI_RESET << "\n";
        }
    }
    std::cout << "  " << ANSI_BLUE << "└─────┴─────┴─────┘" << ANSI_RESET << "\n\n";
}

bool TicTacToe::makeMove(int row, int col, char symbol) {
    if (row < 0 || row >= 3 || col < 0 || col >= 3 || board[row][col] != ' ') {
        return false;
    }
    board[row][col] = symbol;
    return true;
}

bool TicTacToe::checkWin(char symbol) const {
    // Check rows and columns
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) return true;
        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol) return true;
    }
    // Check diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) return true;
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) return true;
    
    return false;
}

bool TicTacToe::checkDraw() const {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

bool TicTacToe::hasMovesLeft(char tempBoard[3][3]) const {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (tempBoard[i][j] == ' ') return true;
        }
    }
    return false;
}

int TicTacToe::evaluateBoard(char tempBoard[3][3]) const {
    // Check rows
    for (int row = 0; row < 3; row++) {
        if (tempBoard[row][0] == tempBoard[row][1] && tempBoard[row][1] == tempBoard[row][2]) {
            if (tempBoard[row][0] == aiSymbol) return +10;
            else if (tempBoard[row][0] == humanSymbol) return -10;
        }
    }
    // Check columns
    for (int col = 0; col < 3; col++) {
        if (tempBoard[0][col] == tempBoard[1][col] && tempBoard[1][col] == tempBoard[2][col]) {
            if (tempBoard[0][col] == aiSymbol) return +10;
            else if (tempBoard[0][col] == humanSymbol) return -10;
        }
    }
    // Check diagonals
    if (tempBoard[0][0] == tempBoard[1][1] && tempBoard[1][1] == tempBoard[2][2]) {
        if (tempBoard[0][0] == aiSymbol) return +10;
        else if (tempBoard[0][0] == humanSymbol) return -10;
    }
    if (tempBoard[0][2] == tempBoard[1][1] && tempBoard[1][1] == tempBoard[2][0]) {
        if (tempBoard[0][2] == aiSymbol) return +10;
        else if (tempBoard[0][2] == humanSymbol) return -10;
    }
    return 0;
}

int TicTacToe::minimax(char tempBoard[3][3], int depth, bool isMaximizing) {
    int score = evaluateBoard(tempBoard);

    // If AI has won the game return its evaluated score
    if (score == 10) return score - depth;

    // If Human has won the game return its evaluated score
    if (score == -10) return score + depth;

    // If there are no more moves and no winner, then it's a draw
    if (!hasMovesLeft(tempBoard)) return 0;

    if (isMaximizing) {
        int best = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (tempBoard[i][j] == ' ') {
                    tempBoard[i][j] = aiSymbol;
                    best = std::max(best, minimax(tempBoard, depth + 1, false));
                    tempBoard[i][j] = ' ';
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (tempBoard[i][j] == ' ') {
                    tempBoard[i][j] = humanSymbol;
                    best = std::min(best, minimax(tempBoard, depth + 1, true));
                    tempBoard[i][j] = ' ';
                }
            }
        }
        return best;
    }
}

std::pair<int, int> TicTacToe::getBestMove() {
    int bestVal = -1000;
    std::pair<int, int> bestMove = {-1, -1};

    char tempBoard[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            tempBoard[i][j] = board[i][j];
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (tempBoard[i][j] == ' ') {
                tempBoard[i][j] = aiSymbol;
                int moveVal = minimax(tempBoard, 0, false);
                tempBoard[i][j] = ' ';

                if (moveVal > bestVal) {
                    bestMove = {i, j};
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

void TicTacToe::play() {
    bool playing = true;
    while (playing) {
        resetBoard();
        
        std::cout << "\n" << ANSI_MAGENTA << "========================================" << ANSI_RESET << "\n";
        std::cout << "      " << ANSI_BOLD << ANSI_CYAN << "TIC TAC TOE - GAME MODE" << ANSI_RESET << "\n";
        std::cout << ANSI_MAGENTA << "========================================" << ANSI_RESET << "\n";
        std::cout << "1. Player vs Player (Local)\n";
        std::cout << "2. Player vs AI (Unbeatable)\n";
        std::cout << "Select mode (1-2): ";

        int modeChoice;
        while (true) {
            if (std::cin >> modeChoice && (modeChoice == 1 || modeChoice == 2)) {
                break;
            }
            std::cout << ANSI_RED << "Invalid choice. Please enter 1 or 2: " << ANSI_RESET;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        vsAI = (modeChoice == 2);

        if (vsAI) {
            std::cout << "\nChoose your symbol (X goes first, O goes second):\n";
            std::cout << "1. Play as X (Cyan)\n";
            std::cout << "2. Play as O (Yellow)\n";
            std::cout << "Your choice (1-2): ";
            int symChoice;
            while (true) {
                if (std::cin >> symChoice && (symChoice == 1 || symChoice == 2)) {
                    break;
                }
                std::cout << ANSI_RED << "Invalid choice. Please enter 1 or 2: " << ANSI_RESET;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }

            if (symChoice == 1) {
                humanSymbol = 'X';
                aiSymbol = 'O';
            } else {
                humanSymbol = 'O';
                aiSymbol = 'X';
            }
        }

        bool gameActive = true;
        displayBoard();

        while (gameActive) {
            int row = -1, col = -1;

            if (vsAI && currentPlayer == aiSymbol) {
                std::cout << ANSI_YELLOW << "AI is planning the perfect move..." << ANSI_RESET << "\n";
                // Let the AI calculate its move
                std::pair<int, int> bestMove = getBestMove();
                row = bestMove.first;
                col = bestMove.second;
                makeMove(row, col, aiSymbol);
                std::cout << "AI placed " << aiSymbol << " at (" << (row + 1) << ", " << (col + 1) << ").\n";
            } else {
                // Human player's turn
                std::cout << "Player " << (currentPlayer == 'X' ? ANSI_CYAN : ANSI_YELLOW) << currentPlayer << ANSI_RESET 
                          << ", enter your move (row [1-3] and column [1-3] separated by space): ";
                
                while (true) {
                    if (std::cin >> row >> col) {
                        // Adjusting to 0-indexed values
                        row--;
                        col--;
                        if (makeMove(row, col, currentPlayer)) {
                            break;
                        }
                    }
                    std::cout << ANSI_RED << "Invalid move. Enter row (1-3) and col (1-3) of an empty cell: " << ANSI_RESET;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }

            // Show updated board
            displayBoard();

            // Check if current player won
            if (checkWin(currentPlayer)) {
                if (vsAI && currentPlayer == aiSymbol) {
                    std::cout << ANSI_RED << "🤖 AI wins! Better luck next time!" << ANSI_RESET << "\n\n";
                } else if (vsAI && currentPlayer == humanSymbol) {
                    std::cout << ANSI_GREEN << "🏆 Congratulations! You beat the AI!" << ANSI_RESET << "\n\n";
                } else {
                    std::cout << ANSI_GREEN << "🎉 Player " << currentPlayer << " wins the game!" << ANSI_RESET << "\n\n";
                }
                gameActive = false;
            } else if (checkDraw()) {
                std::cout << ANSI_BLUE << "🤝 It's a draw! Well played both!" << ANSI_RESET << "\n\n";
                gameActive = false;
            } else {
                // Switch players
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        // Ask for replay
        std::cout << "Would you like to play Tic Tac Toe again? (y/n): ";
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
