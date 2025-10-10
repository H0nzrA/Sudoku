#ifndef CONSTANT_HPP
#define CONSTANT_HPP

#include <SDL2/SDL.h>

namespace Constants
{
    namespace Window
    {
        inline const int WIDTH = 800;
        inline const int HEIGHT = 600;
    }

    namespace Colors
    {
        inline const SDL_Color BACKGROUND = {30, 30, 30, 1};
        inline const SDL_Color BOARD_LINES_COLOR = {80, 80, 80, 1};
        inline const SDL_Color BOARD_THICKLINES_COLOR = {0, 0, 0, 1};
        // inline const SDL_Color BOARD_THICKLINES_COLOR = {255, 255, 255, 255};
        inline const SDL_Color BOARD_BG_COLOR = {193, 154, 107, 1};
    }

    namespace Board
    {
        inline const int GRID_SIZE = 9;
        inline const int WIDTH = 540;
        inline const int HEIGHT = 540;

    }
}
#endif