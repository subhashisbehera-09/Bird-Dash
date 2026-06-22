#include "game.h"
using namespace sf;
#include<sstream>
Game::Game(RenderWindow& window)
    : win(window),difficulty(MEDIUM), is_enter_pressed(false),run_game(true),start_monitoring(false),pipe_counter(71),pipe_spawn_time(70),score(0),paused(false)
{
    Pipe::loadTextures();
    win.setFramerateLimit(60);
	bg_texture.loadFromFile("assets/bg.png");
    bg_texture.setSmooth(false);
    bg_sprite.setTexture(bg_texture);
    bg_sprite.setScale(1.5f, 1.5f);
    bg_sprite.setPosition(0.f, -250.f);
	high_score = 0;


	font.loadFromFile("assets/KOMIKAP_.ttf");
	restart_text.setFont(font);
	restart_text.setCharacterSize(48);
	restart_text.setFillColor(Color::White);
	restart_text.setPosition(150, 650);
	restart_text.setString("Restart Game!!");

	score_text.setFont(font);
	score_text.setCharacterSize(24);
	score_text.setFillColor(Color::White);
	score_text.setPosition(15, 15);
	score_text.setString("Score: 0");

	high_score_text.setFont(font);
    high_score_text.setCharacterSize(30);
    high_score_text.setFillColor(sf::Color::Yellow);
    high_score_text.setPosition(380, 13);

	reg_no.setFont(font);
	reg_no.setCharacterSize(20);
	reg_no.setFillColor(sf::Color::	Blue);
	reg_no.setPosition(15,700);
	reg_no.setString("Reg no:2341002126");

	flap_buffer.loadFromFile("assets/flap.wav");
    flap_sound.setBuffer(flap_buffer);

	bg_music.openFromFile("assets/bgsound.wav");
    bg_music.setLoop(true);
    bg_music.play();

	hit_buffer.loadFromFile("assets/collision.wav");
	hit_sound.setBuffer(hit_buffer);

switch(difficulty)
{
    case EASY:
        Pipe::setPipeDistance(220);
        break;

    case MEDIUM:
        Pipe::setPipeDistance(170);
        break;

    case HARD:
        Pipe::setPipeDistance(130);
        break;
}
difficulty_text.setFont(font);
difficulty_text.setCharacterSize(35);
difficulty_text.setFillColor(Color::White);

difficulty_text.setString(
    "Press 1 : EASY\n"
    "Press 2 : MEDIUM\n"
    "Press 3 : HARD"
);

difficulty_text.setPosition(180, 200);

	
}
void Game::doProcessing(sf::Time& dt)
{
	if (is_enter_pressed)
	{
		

		if (pipe_counter > pipe_spawn_time)
		{
			pipes.push_back(Pipe(dist(rd)));
			pipe_counter = 0;
		}
		pipe_counter++;

		for (int i = 0;i < pipes.size();i++)
		{
			pipes[i].update(dt);
			if (pipes[i].getRightBound() < 0)
			{
				pipes.erase(pipes.begin() + i);
			}
		}

		checkCollisions();
		checkScore();
	}
	bird.update(dt);
}
void Game::startGameLoop() {
    Clock clock;

    while (win.isOpen()) {
        Time dt = clock.restart();

        Event e;
        while (win.pollEvent(e)) {
            if (e.type == Event::Closed)
                win.close();

            if (e.type == Event::KeyPressed && run_game) {
                if (e.key.code == Keyboard::Enter && !is_enter_pressed) {
                    is_enter_pressed = true;
                    bird.setShouldFly(true);
                }

                if (e.key.code == Keyboard::Space && is_enter_pressed) {
                    bird.flapBird(dt);
					flap_sound.play();
                }
				if (e.key.code == Keyboard::P)
        {
            paused = !paused;
        }
		if (e.key.code == Keyboard::Num1)
{
    difficulty = EASY;
    Pipe::setPipeDistance(220);
	 is_enter_pressed = true;

    bird.setShouldFly(true);
}

if (e.key.code == Keyboard::Num2)
{
    difficulty = MEDIUM;
    Pipe::setPipeDistance(170);
	 is_enter_pressed = true;

    bird.setShouldFly(true);
}

if (e.key.code == Keyboard::Num3)
{
    difficulty = HARD;
    Pipe::setPipeDistance(130);
	 is_enter_pressed = true;

    bird.setShouldFly(true);
}
				
            }
            if (e.type == sf::Event::MouseButtonPressed && e.mouseButton.button == sf::Mouse::Left && !run_game)
			{
				
				if (restart_text.getGlobalBounds().contains(e.mouseButton.x, e.mouseButton.y))
				{
					restartGame();
				}
				
			}
        }
		if (!paused)
{
    doProcessing(dt);
}
        
        win.clear();

        draw();
        win.display();
    }
}
void Game::checkCollisions() {
    if (pipes.size() > 0)
	{
		if (pipes[0].sprite_down.getGlobalBounds().intersects(bird.bird_sprite.getGlobalBounds()) ||
			pipes[0].sprite_up.getGlobalBounds().intersects(bird.bird_sprite.getGlobalBounds()) ||
			bird.bird_sprite.getGlobalBounds().top >= 540)
		{
			is_enter_pressed = false;
			run_game = false;
			hit_sound.play();
		}
	}
}
void Game::checkScore() 
    {
	if (pipes.size() > 0)
	{
		if (!start_monitoring)
		{
			if (bird.bird_sprite.getGlobalBounds().left > pipes[0].sprite_down.getGlobalBounds().left &&
				bird.getRightBound() < pipes[0].getRightBound())
			{
				start_monitoring = true;
			}
		}
		else
		{
			if (bird.bird_sprite.getGlobalBounds().left > pipes[0].getRightBound())
			{
				score++;
				score_text.setString("Score: " + toString(score));
				start_monitoring = false;
				if(score > high_score)
{
    high_score = score;

    
}
			}
		}
	}

}

void Game::draw() {
	
    win.draw(bg_sprite);
    for(Pipe& pipe:pipes){
        win.draw(pipe.sprite_down);
        win.draw(pipe.sprite_up);
    }
    win.draw(bird.bird_sprite);
    win.draw(score_text);
	high_score_text.setString(
    "High Score: " + std::to_string(high_score)
);
win.draw(high_score_text);
if (!is_enter_pressed)
{
    win.draw(difficulty_text);
}
win.draw(reg_no);
    if (!run_game)
	{
		win.draw(restart_text);
	}

}

void Game::restartGame()
{
	bird.resetBirdPosition();
	bird.setShouldFly(false);
	run_game = true;
	is_enter_pressed = false;
	pipe_counter = 71;
	pipes.clear();
	score = 0;
	score_text.setString("Score: 0");
}

std::string Game::toString(int num)
{	
	std::stringstream ss;
	ss << num;
	return ss.str();
}