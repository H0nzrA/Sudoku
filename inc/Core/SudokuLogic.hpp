#ifndef SUDOKU_LOGIC_HPP
#define SUDOKU_LOGIC_HPP

#include "Components/Digit.hpp"
#include "Utils/Constants.hpp"
#include <vector>

class SudokuLogic
{
    private:
        std::vector<std::vector<Digit>>& digits;

    public:
        SudokuLogic(std::vector<std::vector<Digit>>& digits);

        bool    is_valid(int posX, int posY, int val);
};

#endif