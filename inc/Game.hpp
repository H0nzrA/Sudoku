#ifndef GAME_HPP
#define GAME_HPP

#include <SDL2/SDL.h>
#include <iostream>
#include "error_managment.hpp"
#include "Constants.hpp"
#include "Utils.hpp"
#include "Board.hpp"

class Game
{
    private:
        SDL_Window*     window;
        bool            running;
        SDL_Event       event;
        SDL_Renderer*   renderer;
        Board board;

    public:
        Game();
        ~Game();
        void    run();

    private:
        void    eventHandling();
        void    draw();
};

#endif