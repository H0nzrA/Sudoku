#ifndef GAME_HPP
#define GAME_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include "Utils/error_managment.hpp"
#include "Utils/Constants.hpp"
#include "Utils/Others.hpp"
#include "Components/Board.hpp"
#include "Core/Solve_backtracking.hpp"

class Game
{
    private:
        SDL_Window*     window;
        bool            running;
        SDL_Event       event;
        SDL_Renderer*   renderer;
        Board           board;
        Solving_backtrack   ai;

    public:
        Game();
        ~Game();
        void    run();

    private:
        void    eventHandling();
        void    draw();
};

#endif