#pragma once
#include "SFML/Graphics.hpp"
#include <SFML/Audio.hpp>
#include "Apple.h"
#include "Snake.h"


namespace SnakeGame
{
	struct Game;

	struct GameStatePlayingData
	{
		sf::Texture snakeHeadTexture;
		sf::Texture snakeBodyTexture;
		sf::Texture appleTexture;
		sf::Font font;

		float delayForStart = 0.f;
		float delayForEnd = 0.f;

		Snake snake;
		Apple apple;
		int numEatenApples = 0;
		float snakeSpeed = 0.f;
		int pointsPerApple = 0;
		int playerScore = 0;
		bool gameOver = false;

		sf::Text scoreText;
		sf::Text inputHintText;
		sf::RectangleShape backgroundCell;
		sf::Text startTimerText;

		sf::SoundBuffer eatBuffer;
		sf::SoundBuffer deathBuffer;
		sf::Music startMusic;
		sf::SoundBuffer endBuffer;

		sf::Sound eatSound;
		sf::Sound deathSound;
		sf::Sound endSound;

		bool isMusicEnable = false;
		bool isSoundEnable = false;
	};

	void InitGameStatePlaying(GameStatePlayingData& data, Game& game);
	void ShutdownGameStatePlaying(GameStatePlayingData& data, Game& game);
	void HandleGameStatePlayingWindowEvent(GameStatePlayingData& data, Game& game, const sf::Event& event);
	void UpdateGameStatePlaying(GameStatePlayingData& data, Game& game, float timeDelta);
	void DrawGameStatePlaying(GameStatePlayingData& data, Game& game, sf::RenderWindow& window);
	void ChangeDifficulty(GameStatePlayingData& data, Game& game);
}
