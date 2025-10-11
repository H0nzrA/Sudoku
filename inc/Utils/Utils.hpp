#ifndef UTILS_HPP
#define UTILS_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include "Utils/error_managment.hpp"

namespace Utils
{
    inline void render_draw_color(SDL_Renderer* renderer, SDL_Color c)
    {
        SDL_SetRenderDrawColor(
            renderer,
            c.r,
            c.g,
            c.b,
            c.a
        );
    }

    inline void load_font(std::string& font_path, TTF_Font* font)
    {
        font = TTF_OpenFont(font_path.c_str(), 20);

        if (font == nullptr)
        {
            ErrorManager::throw_error("Loading font : " + font_path, TTF_GetError());
        }
    }
}

#endif