#include "Board.h"

#include <algorithm>
#include <iostream>
#include <random>

Board::Board() = default;

bool Board::createGrid(const std::vector<int>& numbers) {
    if (numbers.size() != static_cast<std::size_t>(SIZE * SIZE)) return false;

    int counts[PAIRS + 1] = {};
    for (int value : numbers) {
        if (value < 1 || value > PAIRS) return false;
        ++counts[value];
    }
    for (int value = 1; value <= PAIRS; ++value) {
        if (counts[value] != 2) return false;
    }

    std::vector<int> shuffled = numbers;
    std::random_device device;
    std::mt19937 generator(device());
    std::shuffle(shuffled.begin(), shuffled.end(), generator);

    for (int i = 0; i < SIZE * SIZE; ++i) {
        grid[i / SIZE][i % SIZE] = shuffled.at(static_cast<std::size_t>(i));
        matched[i / SIZE][i % SIZE] = false;
    }
    return true;
}

bool Board::checkPairs() const {
    int counts[PAIRS + 1] = {};
    for (const auto& row : grid) {
        for (int value : row) {
            if (value < 1 || value > PAIRS) return false;
            ++counts[value];
        }
    }
    for (int value = 1; value <= PAIRS; ++value) {
        if (counts[value] != 2) return false;
    }
    return true;
}

void Board::displayBoard(int firstSelection, int secondSelection) const {
    std::cout << "\n      1   2   3   4\n";
    for (int row = 0; row < SIZE; ++row) {
        std::cout << "  " << row + 1 << "   ";
        for (int column = 0; column < SIZE; ++column) {
            const int selection = row * SIZE + column;
            if (matched[row][column] || selection == firstSelection || selection == secondSelection) {
                std::cout << ' ' << grid[row][column] << "  ";
            } else {
                std::cout << "[ ] ";
            }
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

bool Board::isMatched(int selection) const {
    return isValidSelection(selection) && matched[rowOf(selection)][columnOf(selection)];
}

bool Board::isValidSelection(int selection) const {
    return selection >= 0 && selection < SIZE * SIZE;
}

int Board::valueAt(int selection) const {
    if (!isValidSelection(selection)) return -1;
    return grid[rowOf(selection)][columnOf(selection)];
}

bool Board::markMatched(int firstSelection, int secondSelection) {
    if (!isValidSelection(firstSelection) || !isValidSelection(secondSelection) ||
        firstSelection == secondSelection) return false;
    matched[rowOf(firstSelection)][columnOf(firstSelection)] = true;
    matched[rowOf(secondSelection)][columnOf(secondSelection)] = true;
    return true;
}

bool Board::allMatched() const {
    for (const auto& row : matched) {
        for (bool cell : row) {
            if (!cell) return false;
        }
    }
    return true;
}

int Board::rowOf(int selection) { return selection / SIZE; }
int Board::columnOf(int selection) { return selection % SIZE; }
