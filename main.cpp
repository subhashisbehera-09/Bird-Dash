#include <SFML/Graphics.hpp>
using namespace sf;
#include  "game.h"

int main(){
    VideoMode vm(600,768);
    RenderWindow win(vm,"Flappy Bird Game");
    Game game(win);
    game.startGameLoop();
   
    return 0;
}