#ifndef DIGIT_HPP
#define DIGIT_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include "Utils/Constants.hpp"
#include "Utils/Others.hpp"

class Digit
{
    private:
        int                 value;
        bool                is_change;
        std::string         display_value;

        SDL_Rect            rect;
        SDL_Rect            text_rect;
        SDL_Color           color;

        bool                selected;
        bool                fixed;
        TTF_Font*           font;

        SDL_Surface*        surface;
        SDL_Texture*        texture;

    public:
        Digit(TTF_Font* font, const SDL_Rect rect);
        ~Digit();

    private:
        void    update_texture(SDL_Renderer* ren);

    public:
        void    draw(SDL_Renderer* ren);

        void    setValue(int value);
        int     getValue() const;

        void    setFixed(bool val);
        bool    getFixed() const;
};

#endif