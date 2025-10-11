#include "Components/Board.hpp"

Board::Board() :
    width(Constants::Board::WIDTH), height(Constants::Board::HEIGHT)
{
    x = (Constants::Window::WIDTH - width) / 2;
    y = (Constants::Window::HEIGHT - height) / 2;
    cell_width = width / Constants::Board::GRID_SIZE;
    cell_height = height / Constants::Board::GRID_SIZE;
}

Board::~Board()
{}

void    Board::draw(SDL_Renderer* renderer)
{
    Utils::render_draw_color(renderer, Constants::Colors::BOARD_BG_COLOR),
    rect = {x, y, width, height};
    SDL_RenderFillRect(renderer, &rect);

    int i = 0;

    while (i <= Constants::Board::GRID_SIZE)
    {
        SDL_Color c = (i % 3 == 0) ? 
                        Constants::Colors::BOARD_THICKLINES_COLOR : 
                        Constants::Colors::BOARD_LINES_COLOR;
        Utils::render_draw_color(renderer, c);

        SDL_RenderDrawLine(renderer, x + (i * cell_width), y, x + (i * cell_width), y + height);
        SDL_RenderDrawLine(renderer, x, y + (i * cell_height), x + width, y + (i * cell_height));
        i++;
    }
}