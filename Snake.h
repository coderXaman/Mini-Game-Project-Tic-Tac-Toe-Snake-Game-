#ifndef SNAKE_H
#define SNAKE_H

#include <vector>

class Snake {
private:
    // Game settings
    const int width = 20;
    const int height = 17;
    
    // Game state variables
    bool gameOver;
    int score;
    int highScore;
    int x, y; // Head coordinates
    int fruitX, fruitY; // Fruit coordinates
    int speedMs; // Delay in milliseconds (controls difficulty)
    
    enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN } dir;
    
    std::vector<int> tailX;
    std::vector<int> tailY;
    int nTail;

    void setup();
    void draw() const;
    void handleInput();
    void updateLogic();
    void spawnFruit();

public:
    Snake();
    void play();
};

#endif // SNAKE_H
