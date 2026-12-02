#include "Rules.h"

#include <iostream>

bool Rules::checkMatch(const Board& board, int firstSelection, int secondSelection) const {
    return board.valueAt(firstSelection) == board.valueAt(secondSelection);
}

void Rules::correctPair(Board& board, int firstSelection, int secondSelection) {
    board.markMatched(firstSelection, secondSelection);
    ++matchedPairs;
    std::cout << "That's a match!\n";
}

void Rules::incorrectPair() const {
    std::cout << "Those numbers do not match. Press Enter to hide them.";
    std::cin.ignore(10000, '\n');
    std::cin.get();
}

void Rules::recordAttempt() { ++attempts; }

bool Rules::gameOver(const Board& board) const { return board.allMatched(); }

void Rules::displayScore() const {
    std::cout << "\nYou found all " << matchedPairs << " pairs in " << attempts << " attempts.\n";
}

int Rules::getAttempts() const { return attempts; }
