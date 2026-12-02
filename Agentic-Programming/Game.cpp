#include "Game.h"

#include <iostream>
#include <sstream>
#include <string>

Game::Game() {
    for (int number = 1; number <= Board::PAIRS; ++number) {
        numbers.push_back(number);
        numbers.push_back(number);
    }
}

bool Game::inputSelection(const char* prompt, int& selection) {
    std::string line;
    while (true) {
        std::cout << prompt << " (row, column; for example 2, 3): ";
        if (!std::getline(std::cin, line)) return false;

        // Accept either "2, 3" or "2 3" while keeping input to one line.
        for (char& character : line) {
            if (character == ',') character = ' ';
        }
        std::istringstream input(line);
        int row = 0;
        int column = 0;
        std::string extra;
        if (!(input >> row >> column) || (input >> extra)) {
            std::cout << "Enter a row and column, such as 2, 3.\n";
            continue;
        }
        if (row < 1 || row > Board::SIZE || column < 1 || column > Board::SIZE) {
            std::cout << "Row and column must both be from 1 to 4.\n";
            continue;
        }

        selection = (row - 1) * Board::SIZE + (column - 1);
        if (board.isMatched(selection)) {
            std::cout << "That square is already matched. Choose another.\n";
            continue;
        }
        return true;
    }
}

void Game::startGame() {
    if (!board.createGrid(numbers) || !board.checkPairs()) {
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
            std::cout << "Those numbers do not match. Press Enter to hide them.";
            std::string pause;
            if (!std::getline(std::cin, pause)) return;
        }
    }

    board.displayBoard();
    rules.displayScore();
}
