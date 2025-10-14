#include "Core/SudokuLogic.hpp"

SudokuLogic::SudokuLogic(std::vector<std::vector<Digit>>& digits):
    digits(digits)
{}

bool    SudokuLogic::is_valid(int posX, int posY, int val)
{
    int i = 0;

    if (digits[posX][posY].getFixed() == true)
        return false;

    if (val <= 0 || val > 9)
        return false;

    while (i < Constants::Board::GRID_SIZE)
    {
        if (digits[posX][i].getValue() == val)
            return false;
        i++;
    }

    i = 0;
    while (i < Constants::Board::GRID_SIZE)
    {
        if (digits[i][posY].getValue() == val)
            return false;
        i++;
    }

    return true;
}