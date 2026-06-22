#pragma once
#include "bird.h"
#include <vector>
#include"pipe.h"
#include<random>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <fstream>

using namespace sf;
enum Difficulty
{
    EASY,
    MEDIUM,
    HARD
};
class Game{
    public:
        Game(RenderWindow& window);
        RenderWindow& win;
        void  startGameLoop();

private:
    Texture bg_texture,ground_texture;
    Sprite bg_sprite,ground_sprite1,ground_sprite2;
    Bird bird;
    bool is_enter_pressed,run_game;
    bool start_monitoring;
    bool paused;
    int high_score;
    const int move_speed=270;
    void draw();
    void doProcessing(Time &dt);
    void checkCollisions();
    void restartGame();
    void checkScore();
    std::string toString(int);
   int pipe_counter, pipe_spawn_time,score;
	std::vector<Pipe> pipes;
    std::random_device rd;
	std::uniform_int_distribution<int> dist{ 250,550 };
    Font font;
	Text restart_text, score_text;
    SoundBuffer flap_buffer;
    Sound flap_sound;
    Music bg_music;
    SoundBuffer hit_buffer;
    Sound hit_sound;
    Text high_score_text;
    Difficulty difficulty;
    Text difficulty_text;
    Text reg_no;
};