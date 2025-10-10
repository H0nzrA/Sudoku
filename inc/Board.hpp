#ifndef BOARD_HPP
#define BOARD_HPP

#include <SDL2/SDL.h>
#include "Constants.hpp"
#include "Utils.hpp"

class Board
{
    private:
        SDL_Rect rect;
        int x;
        int y;
        int width;
        int height;

        int cell_width;
        int cell_height;

    public:
        Board();
        void draw(SDL_Renderer* renderer);
};

#endif