#include "../inc/Game.hpp"

Game::Game()
{
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
        ErrorManager::throw_error("Initialization", SDL_GetError());

    window = SDL_CreateWindow(
        "Sudoku Solver",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        SDL_WINDOW_SHOWN
    );
    if (window == nullptr)
        ErrorManager::throw_error("Window Creation", SDL_GetError());
}

Game::~Game()
{
    if (window)
    {
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    SDL_Quit();
}

void Game::run()
{
    SDL_Delay(6000);
}