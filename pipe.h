#pragma once
#include <SFML/Graphics.hpp>

class Pipe{
    public:
    Pipe(int);
    sf::Sprite sprite_up,sprite_down;
    static void loadTexture();
    void update(sf::Time& dt);
    static void loadTextures();
    float getRightBound();
    static void setPipeDistance(int distance);
  private:
	static sf::Texture texture_down, texture_up;
	static int pipe_distance, move_speed;

};
