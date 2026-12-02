#include "Game.h"

#include <iostream>
#include <limits>

Game::Game() {
    for (int number = 1; number <= Board::PAIRS; ++number) {
        numbers.push_back(number);
        numbers.push_back(number);
    }
}

bool Game::inputSelection(const char* prompt, int& selection) {
    int row = 0;
    int column = 0;
    std::cout << prompt << " (row and column, 1-4): ";
    if (!(std::cin >> row >> column)) {
        if (std::cin.eof()) return false;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter two numbers.\n";
        return inputSelection(prompt, selection);
    }
    if (row < 1 || row > Board::SIZE || column < 1 || column > Board::SIZE) {
        std::cout << "Row and column must both be from 1 to 4.\n";
        return inputSelection(prompt, selection);
    }

    selection = (row - 1) * Board::SIZE + (column - 1);
    if (board.isMatched(selection)) {
        std::cout << "That square is already matched. Choose another.\n";
        return inputSelection(prompt, selection);
    }
    return true;
}

void Game::startGame() {
    board.createGrid(numbers);
    if (!board.checkPairs()) {
        std::cerr << "Could not create a valid board.\n";
        return;
    }

    std::cout << "Memory Guessing Game\nFind all eight matching pairs.\n";
    while (!rules.gameOver(board)) {
        board.displayBoard();
        if (!inputSelection("Choose the first square", pSelection)) return;
        if (!inputSelection("Choose the second square", cSelection)) return;
        while (cSelection == pSelection) {
            std::cout << "Choose a different square for the second selection.\n";
            if (!inputSelection("Choose the second square", cSelection)) return;
        }

        rules.recordAttempt();
        if (rules.checkMatch(board, pSelection, cSelection)) {
            rules.correctPair(board, pSelection, cSelection);
        } else {
            board.displayBoard(pSelection, cSelection);
            rules.incorrectPair();
        }
    }

    board.displayBoard();
    rules.displayScore();
}
