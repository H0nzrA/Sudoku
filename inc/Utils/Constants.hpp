#ifndef CONSTANT_HPP
#define CONSTANT_HPP

#include <SDL2/SDL.h>
#include <string>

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
        inline const SDL_Color BOARD_BG_COLOR = {193, 154, 107, 1};
        inline const SDL_Color HIGHLIGHT_CELL_COLOR = {163, 124, 77, 255};
        inline const SDL_Color HIGHLIGHT_CELL_COLOR_WARNING = {208, 52, 44, 160};
        inline const SDL_Color FIXED_CELL_COLOR = {225, 225, 123, 255};
        inline const SDL_Color DIGIT_COLOR = {0, 0, 0, 255};
    }

    namespace Board
    {
        inline const int GRID_SIZE = 9;
        inline const int WIDTH = 540;
        inline const int HEIGHT = 540;
        inline std::string FONT_PATH = "Assets/Font/font.ttf";
    }
}
#endif