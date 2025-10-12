#ifndef BOARD_HPP
#define BOARD_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "Utils/Constants.hpp"
#include "Utils/Others.hpp"
#include "Components/Digit.hpp"
#include <vector>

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
        bool        editing;
        int         selected_row;
        int         selected_col;

        TTF_Font*   font;

        std::vector<std::vector<Digit>> digits;

    public:
        Board();
        ~Board();

    public:
        void    draw(SDL_Renderer* renderer);
        void    handle_key(SDL_Keycode code);
        void    handle_text_input(const char* text);

    private:
        void    update_highlight_rect();
};

#endif