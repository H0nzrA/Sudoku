#ifndef GAME_HPP
#define GAME_HPP

#include <SDL2/SDL.h>
#include <iostream>
#include "error_managment.hpp"

class Game
{
    private:
        SDL_Window*     window;
        bool            running;
        SDL_Event       event;

    public:
        Game();
        ~Game();
        void    run();

    private:
        void    eventHandling();
};

#endif