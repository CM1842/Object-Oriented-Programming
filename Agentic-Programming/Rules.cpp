#include "Rules.h"

#include <iostream>

bool Rules::checkMatch(const Board& board, int firstSelection, int secondSelection) const {
    if (!board.isValidSelection(firstSelection) || !board.isValidSelection(secondSelection) ||
        firstSelection == secondSelection) return false;
    return board.valueAt(firstSelection) == board.valueAt(secondSelection);
}

void Rules::correctPair(Board& board, int firstSelection, int secondSelection) {
    if (!board.isValidSelection(firstSelection) || !board.isValidSelection(secondSelection) ||
        firstSelection == secondSelection || board.isMatched(firstSelection) ||
        board.isMatched(secondSelection) || !checkMatch(board, firstSelection, secondSelection)) {
        return;
    }
    if (!board.markMatched(firstSelection, secondSelection)) return;
    ++matchedPairs;
    std::cout << "That's a match!\n";
}

void Rules::recordAttempt() { ++attempts; }

bool Rules::gameOver(const Board& board) const { return board.allMatched(); }

void Rules::displayScore() const {
    std::cout << "\nYou found all " << matchedPairs << " pairs in " << attempts << " attempts.\n";
}

int Rules::getAttempts() const { return attempts; }
