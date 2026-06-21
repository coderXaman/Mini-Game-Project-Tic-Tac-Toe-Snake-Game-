#ifndef TIC_TAC_TOE_H
#define TIC_TAC_TOE_H

#include <utility>

class TicTacToe {
private:
    char board[3][3];
    char currentPlayer;
    bool vsAI;
    char humanSymbol;
    char aiSymbol;

    void resetBoard();
    void displayBoard() const;
    bool makeMove(int row, int col, char symbol);
    bool checkWin(char symbol) const;
    bool checkDraw() const;
    
    // Minimax AI functions
    int minimax(char tempBoard[3][3], int depth, bool isMaximizing);
    int evaluateBoard(char tempBoard[3][3]) const;
    bool hasMovesLeft(char tempBoard[3][3]) const;
    std::pair<int, int> getBestMove();

public:
    TicTacToe();
    void play();
};

#endif // TIC_TAC_TOE_H
