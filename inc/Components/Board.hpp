#ifndef BOARD_HPP
#define BOARD_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "Utils/Constants.hpp"
#include "Utils/Others.hpp"
#include "Components/Digit.hpp"
#include "Core/SudokuLogic.hpp"
#include <vector>
#include <random>

class Board
{
    private:
        SDL_Rect    rect;
        int         x;
        int         y;
        int         width;
        int         height;

        int         cell_width;
        int         cell_height;

        SDL_Rect    highlight_rect;
        SDL_Color   highlight_rect_color;
        bool        editing;
        int         selected_row;
        int         selected_col;

        TTF_Font*   font;

        std::vector<std::vector<Digit>> digits;
        SudokuLogic logic;

    public:
        Board();
        ~Board();

    private:
        std::mt19937                        gen;
        std::uniform_int_distribution<int>  dist;
        int                                 gen_num;

    public:
        void    draw(SDL_Renderer* renderer);
        void    handle_key(SDL_Keycode code);
        void    handle_text_input(const char* text);
        std::vector<std::vector<Digit>>& get_digits();

    private:
        void    generate_fixed_cell(int g_many);
        void    update_highlight_rect();
        void    update_highlight_rect_color(bool is_normal);
};

#endif