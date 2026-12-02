#ifndef AGENTIC_PROGRAMMING_GAME_H
#define AGENTIC_PROGRAMMING_GAME_H

#include "Board.h"
#include "Rules.h"

#include <vector>

class Game {
public:
    Game();
    void startGame();

private:
    std::vector<int> numbers;
    int pSelection = -1;
    int cSelection = -1;
    Board board;
    Rules rules;

    bool inputSelection(const char* prompt, int& selection);
};

#endif
