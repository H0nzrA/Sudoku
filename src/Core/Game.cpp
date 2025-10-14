#include "Core/Game.hpp"

Game::Game() :
        running(true),
        ai(board.get_digits())
{
    // Initialize window
    window = SDL_CreateWindow(
        "Sudoku Solver",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        Constants::Window::WIDTH,
        Constants::Window::HEIGHT,
        SDL_WINDOW_SHOWN
    );
    if (window == nullptr)
        ErrorManager::throw_error("Window Creation", SDL_GetError());

    // Initialize Renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == nullptr)
        ErrorManager::throw_error("Renderer Creation", SDL_GetError());

    // ai.initialize(board.get_digits());
    SDL_StartTextInput();
}

Game::~Game()
{
    if (window)
    {
        SDL_DestroyWindow(window);
        window = nullptr;
        std::cout << "[Window destroyed]" << std::endl;
    }
    
    if (renderer)
    {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
        std::cout << "[Render destroyed]" << std::endl;
    }

    SDL_StopTextInput();
    SDL_Quit();
}

void    Game::run()
{
    std::cout << "[Starting] ... " << std::endl;
    /* Main loop */
    while (running)
    {
        eventHandling();
        draw();
    }
    std::cout << " ... [Closing]" << std::endl;
}

void    Game::eventHandling()
{
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_QUIT:
                running = false;
                break;

            case SDL_KEYDOWN:
                board.handle_key(event.key.keysym.sym);
                if (event.key.keysym.sym == SDLK_a)
                    ai.solve();
                break;

            case SDL_TEXTINPUT:
                board.handle_text_input(event.text.text);
                break;

            default:
                break;
        }
    }
}

void    Game::draw()
{
    // Background color and render
    Others::render_draw_color(renderer, Constants::Colors::BACKGROUND);
    SDL_RenderClear(renderer);

    board.draw(renderer);

    SDL_RenderPresent(renderer);
}