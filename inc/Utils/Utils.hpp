#ifndef UTILS_HPP
#define UTILS_HPP

#include <SDL2/SDL.h>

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
}

#endif