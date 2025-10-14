#include "Core/Solve_backtracking.hpp"

Solving_backtrack::Solving_backtrack(std::vector<std::vector<Digit>>& d) :
    digits(d),
    max_size(Constants::Board::GRID_SIZE),
    logic(d)
{
    std::cout << "'digits' pass in constructor\n";
}

bool    Solving_backtrack::backtrack(int row, int col)
{
    if (row >= max_size)
        return true;

    if (col >= max_size)
        return backtrack(row + 1, 0);

    if (digits[row][col].getFixed() == true)
        return backtrack(row, col + 1);

    int val = 1;
    while (val <= max_size)
    {

        if (logic.is_valid(row, col, val))
        {
            digits[row][col].setValue(val);

            if (backtrack(row, col + 1))
                return true;

            digits[row][col].setValue(0);
        }

        val++;
    }

    return false;
}

bool    Solving_backtrack::solve()
{
    int i = 0;
    int j = 0;

    while (i < max_size)
    {
        j = 0;
        while (j < max_size)
        {
            if (digits[i][j].getFixed() == false)
                digits[i][j].setValue(0);
            j++;
        }

        i++;
    }

    if (backtrack(0, 0))
    {
        std::cout << "Puzzle Solve\n";
        return true;
    }
    else
        std::cout << "404 - not found\n";
    return false;
}

void    Solving_backtrack::initialize(std::vector<std::vector<Digit>>& digits)
{
    this->digits = digits;
}