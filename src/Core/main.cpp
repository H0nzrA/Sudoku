#include "Core/Game.hpp"

int main(void)
{
    Others::initialize_SDL_lib();
    Game game;

    try
    {
        game.run();
    }
    catch (const std::runtime_error& e)
    {
        std::cerr << "[Error] : " << e.what() << std::endl;
        return (1);
    }
    return (0);
}