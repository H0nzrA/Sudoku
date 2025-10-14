#include "Components/Board.hpp"

Board::Board() :
    width(Constants::Board::WIDTH),
    height(Constants::Board::HEIGHT),
    highlight_rect_color(Constants::Colors::HIGHLIGHT_CELL_COLOR),
    editing(false),
    selected_row(4),
    selected_col(4),
    logic(digits),
    gen(std::random_device{}()),
    gen_num(18)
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

    dist = std::uniform_int_distribution<int>(0, 8);
    generate_fixed_cell(gen_num);
}

Board::~Board()
{}

void    Board::draw(SDL_Renderer* renderer)
{
    Others::render_draw_color(renderer, Constants::Colors::BOARD_BG_COLOR);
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
    Others::render_draw_color(renderer, highlight_rect_color);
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
            update_highlight_rect_color(true);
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

void    Board::update_highlight_rect_color(bool is_normal)
{
    if (is_normal)
        highlight_rect_color = Constants::Colors::HIGHLIGHT_CELL_COLOR;
    else
        highlight_rect_color = Constants::Colors::HIGHLIGHT_CELL_COLOR_WARNING;
}

void    Board::handle_text_input(const char* text)
{
    if (!editing)
        return ;

    if (logic.is_valid(selected_row, selected_col, text[0] - '0'))
    {
        update_highlight_rect_color(true);
        digits[selected_row][selected_col].setValue(text[0] - '0');
    }
    else
    {
        update_highlight_rect_color(false);
        if (digits[selected_row][selected_col].getFixed() == false)
            digits[selected_row][selected_col].setValue(text[0] - '0');
        else
            return ;
    }
    editing = false;
    SDL_StopTextInput();
}

void    Board::generate_fixed_cell(int g_many)
{
    if (g_many <= 0)
        return ;

    int pos_x = dist(gen);
    int pos_y = dist(gen);
    int val = dist(gen) + 1;

    if (logic.is_valid(pos_x, pos_y, val))
    {
        digits[pos_x][pos_y].setValue(val);
        digits[pos_x][pos_y].setFixed(true);
        generate_fixed_cell(g_many - 1);
    }
    else
        generate_fixed_cell(g_many);
}

std::vector<std::vector<Digit>>& Board::get_digits()
{
    return digits;
}