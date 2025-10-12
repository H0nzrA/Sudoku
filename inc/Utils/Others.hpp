#ifndef OTHERS_HPP
#define OTHERS_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include "Utils/error_managment.hpp"

namespace Others
{
    inline void initialize_SDL_lib()
    {
        if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
            ErrorManager::throw_error("SDL - Initialization", SDL_GetError());

        if (TTF_Init() != 0)
            ErrorManager::throw_error("FONT - Initialization", TTF_GetError());
    }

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

    inline TTF_Font* load_font(std::string& font_path)
    {
        TTF_Font* font;

        font = TTF_OpenFont(font_path.c_str(), 20);

        if (font == nullptr)
            ErrorManager::throw_error("Loading font : " + font_path, TTF_GetError());

        return (font);
    }
}

#endif