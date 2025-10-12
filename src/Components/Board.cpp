#include "Components/Board.hpp"

Board::Board() :
    width(Constants::Board::WIDTH),
    height(Constants::Board::HEIGHT),
    editing(false),
    selected_row(4),
    selected_col(4)
{
    x = (Constants::Window::WIDTH - width) / 2;
    y = (Constants::Window::HEIGHT - height) / 2;
    cell_width = width / Constants::Board::GRID_SIZE;
    cell_height = height / Constants::Board::GRID_SIZE;

    font = Others::load_font(Constants::Board::FONT_PATH);

    int         i = 0;
    int         j = 0;
    SDL_Rect    temp;

    digits.resize(Constants::Board::GRID_SIZE);
    while (i < Constants::Board::GRID_SIZE)
    {
        j = 0;
        while (j < Constants::Board::GRID_SIZE)
        {
            temp = {
                x + j * cell_width,
                y + i * cell_height,
                cell_width,
                cell_height
            };
            digits[i].emplace_back(font, temp);
            digits[i][j].setValue(0);
            j++;
        }
        i++;
    }
}

Board::~Board()
{}

void    Board::draw(SDL_Renderer* renderer)
{
    Others::render_draw_color(renderer, Constants::Colors::BOARD_BG_COLOR),
    rect = {x, y, width, height};
    SDL_RenderFillRect(renderer, &rect);

    int i = 0;
    int j = 0;

    while (i <= Constants::Board::GRID_SIZE)
    {
        SDL_Color c = (i % 3 == 0) ? 
                        Constants::Colors::BOARD_THICKLINES_COLOR : 
                        Constants::Colors::BOARD_LINES_COLOR;
        Others::render_draw_color(renderer, c);

        SDL_RenderDrawLine(renderer, x + (i * cell_width), y, x + (i * cell_width), y + height);
        SDL_RenderDrawLine(renderer, x, y + (i * cell_height), x + width, y + (i * cell_height));
        i++;
    }

    update_highlight_rect();
    Others::render_draw_color(renderer, Constants::Colors::HIGHLIGHT_COLOR);
    SDL_RenderFillRect(renderer, &highlight_rect);

    i = 0;
    j = 0;
    while (i < Constants::Board::GRID_SIZE)
    {
        j = 0;
        while (j < Constants::Board::GRID_SIZE)
        {
            digits[i][j].draw(renderer);
            j++;
        }
        i++;
    }
}

void    Board::handle_key(SDL_Keycode code)
{
    if (editing)
    {
        if (code == SDLK_RETURN || code == SDLK_KP_ENTER || code == SDLK_ESCAPE)
        {
            SDL_StopTextInput();
            editing = false;
        }
        return ;
    }

    switch (code)
    {
        case SDLK_UP:
            if (selected_row > 0)
                selected_row--;
            break;

        case SDLK_DOWN:
            if (selected_row < Constants::Board::GRID_SIZE - 1)
                selected_row++;
            break;

        case SDLK_RIGHT:
            if (selected_col < Constants::Board::GRID_SIZE - 1)
                selected_col++;
            break;

        case SDLK_LEFT:
            if (selected_col > 0)
                selected_col--;
            break;

        case SDLK_RETURN:
        case SDLK_KP_ENTER:
            editing = true;
            SDL_StartTextInput();
            break;

        default:
            break;
    }
}

void    Board::update_highlight_rect()
{
    highlight_rect.x = x + selected_col * cell_width;
    highlight_rect.y = y + selected_row * cell_height;
    highlight_rect.w = cell_width;
    highlight_rect.h = cell_height;
}

void    Board::handle_text_input(const char* text)
{
    if (!editing)
        return ;

    if (digits[selected_row][selected_col].getFixed() == true)
    {
        SDL_StopTextInput();
        editing = false;
        return ;
    }

    if (text[0] >= '0' && text[0] <= '9')
        digits[selected_row][selected_col].setValue(text[0] - '0');

    editing = false;
}