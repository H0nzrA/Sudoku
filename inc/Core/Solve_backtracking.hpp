#ifndef SOLVE_BACKTRACKING_HPP
#define SOLVE_BACKTRACKING_HPP

#include "Components/Digit.hpp"
#include "Core/SudokuLogic.hpp"
#include <vector>
#include <iostream>

class Solving_backtrack
{
    private:
        std::vector<std::vector<Digit>>& digits;
        int max_size;
        SudokuLogic logic;

    public:
        Solving_backtrack(std::vector<std::vector<Digit>>& digits);

    public:
        void    initialize(std::vector<std::vector<Digit>>& digit);
        bool    solve();
    private:
        bool    backtrack(int row, int col);
};

#endif