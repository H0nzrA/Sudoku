#include "../inc/Game.hpp"

int main(void)
{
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