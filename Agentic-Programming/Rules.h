#ifndef AGENTIC_PROGRAMMING_RULES_H
#define AGENTIC_PROGRAMMING_RULES_H

#include "Board.h"

class Rules {
public:
    bool checkMatch(const Board& board, int firstSelection, int secondSelection) const;
    void correctPair(Board& board, int firstSelection, int secondSelection);
    void incorrectPair() const;
    void recordAttempt();
    bool gameOver(const Board& board) const;
    void displayScore() const;
    int getAttempts() const;

private:
    int attempts = 0;
    int matchedPairs = 0;
};

#endif
