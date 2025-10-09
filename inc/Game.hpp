#ifndef GAME_HPP
#define GAME_HPP

#include <SDL2/SDL.h>
#include <iostream>
#include "error_managment.hpp"

class Game
{
    private:
        SDL_Window* window;

    public:
        Game();
        ~Game();

    public:
        void run();
};

#endif