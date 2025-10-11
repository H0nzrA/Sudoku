#ifndef BOARD_HPP
#define BOARD_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "Utils/Constants.hpp"
#include "Utils/Utils.hpp"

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

        TTF_Font*   font;

    public:
        Board();
        ~Board();
        void draw(SDL_Renderer* renderer);
};

#endif