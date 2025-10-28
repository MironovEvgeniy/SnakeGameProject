

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <cstdlib>
#include "Game.h"
#include "GameSettings.h"

const std::string RESOURCES_PATH = "Resources/";

using namespace SnakeGame;

int main()
{
	unsigned int seed = (unsigned int)time(nullptr); 
	srand(seed);

	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Snake Game...ssSssSSSs");
	window.setFramerateLimit(60);

	SnakeGame::Game* game = new SnakeGame::Game();
	InitGame(*game);

	sf::Clock game_clock;
	sf::Time lastTime = game_clock.getElapsedTime();

	while (window.isOpen())
	{
		HandleWindowEvents(*game, window);

		if (!window.isOpen())
		{
			break;
		}

		sf::Time currentTime = game_clock.getElapsedTime();
		float timeDelta = currentTime.asSeconds() - lastTime.asSeconds();
		lastTime = currentTime;

		if (UpdateGame(*game, timeDelta))
		{	
			window.clear();

			DrawGame(*game, window);

			window.display();
		}
		else
		{
			window.close();
		}

	}
	return 0;
}
