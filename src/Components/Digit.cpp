#include "Components/Digit.hpp"

Digit::Digit(TTF_Font* font, const SDL_Rect rect) : 
            value(0),
            is_change(false),
            rect(rect),
            color(Constants::Colors::DIGIT_COLOR),
            selected(false),
            fixed(false),
            font(font)
{
    surface = nullptr;
    texture = nullptr;
    text_rect = {rect.x, rect.y, 0, 0};
}

Digit::~Digit()
{
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void    Digit::draw(SDL_Renderer* ren)
{
    if (value == 0)
        return;

    if (fixed)
    {
        Others::render_draw_color(ren, Constants::Colors::FIXED_CELL_COLOR);
        SDL_RenderFillRect(ren, &rect);
    }

    if (is_change)
        update_texture(ren);
    SDL_RenderCopy(ren, texture, nullptr, &text_rect);
}

void    Digit::update_texture(SDL_Renderer* ren)
{
    int tw;
    int th;

    if (texture)
    {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    surface = TTF_RenderUTF8_Blended(font, display_value.c_str(), color);
    texture = SDL_CreateTextureFromSurface(ren, surface);
    SDL_FreeSurface(surface);
    surface = nullptr;

    SDL_QueryTexture(texture, nullptr, nullptr, &tw, &th);
    text_rect.x = rect.x + ((rect.w - tw) / 2);
    text_rect.y = rect.y + ((rect.h- th) / 2);
    text_rect.w = tw;
    text_rect.h = th;

    is_change = false;
}

void    Digit::setValue(int value)
{
    if (value < 0 || value > 9)
        return ;
    this->value = value;
    this->display_value = (value == 0) ? "" : std::to_string(value);
    is_change = true;
}

int     Digit::getValue() const
{
    return value;
}

void    Digit::setFixed(bool val)
{
    fixed = val;
}

bool    Digit::getFixed() const
{
    return (fixed);
}