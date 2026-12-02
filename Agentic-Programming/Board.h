#ifndef AGENTIC_PROGRAMMING_BOARD_H
#define AGENTIC_PROGRAMMING_BOARD_H

#include <array>
#include <vector>

class Board {
public:
    static constexpr int SIZE = 4;
    static constexpr int PAIRS = (SIZE * SIZE) / 2;

    Board();
    bool createGrid(const std::vector<int>& numbers);
    bool checkPairs() const;
    void displayBoard(int firstSelection = -1, int secondSelection = -1) const;
    bool isMatched(int selection) const;
    bool isValidSelection(int selection) const;
    int valueAt(int selection) const;
    bool markMatched(int firstSelection, int secondSelection);
    bool allMatched() const;

private:
    std::array<std::array<int, SIZE>, SIZE> grid{};
    std::array<std::array<bool, SIZE>, SIZE> matched{};

    static int rowOf(int selection);
    static int columnOf(int selection);
};

#endif
