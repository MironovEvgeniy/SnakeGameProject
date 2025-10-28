#include "GameStatePlaying.h"
#include "Game.h"
#include <assert.h>
#include <string>

namespace SnakeGame
{
	void InitGameStatePlaying(GameStatePlayingData& data, Game& game)
	{
		assert(data.snakeHeadTexture.loadFromFile(RESOURCES_PATH + "Snake_head.png"));
		assert(data.snakeBodyTexture.loadFromFile(RESOURCES_PATH + "Snake_body.png"));
		assert(data.appleTexture.loadFromFile(RESOURCES_PATH + "Apple.png"));
		assert(data.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"));
		assert(data.eatBuffer.loadFromFile(RESOURCES_PATH + "Sound/Maodin204__Lose.wav"));
		assert(data.deathBuffer.loadFromFile(RESOURCES_PATH + "Sound/Owlstorm__Snake_hit.wav"));
		assert(data.startMusic.openFromFile(RESOURCES_PATH + "Sound/Clinthammer__Background_Music.wav"));
		assert(data.endBuffer.loadFromFile(RESOURCES_PATH + "Sound/Death.wav"));

		InitSnake(data.snake, data.snakeHeadTexture, data.snakeBodyTexture);

		InitApple(data.apple, data.appleTexture);
		ResetAppleState(data.apple, data.snake);
	
		ChangeDifficulty(data, game);

		data.delayForStart = 0.f;
		data.delayForEnd = 0.f;
		data.numEatenApples = 0;
		data.playerScore = 0;
		data.gameOver = false;

		data.scoreText.setFont(data.font);
		data.scoreText.setCharacterSize(24);
		data.scoreText.setFillColor(sf::Color::Yellow);
		data.scoreText.setString("Score: " + std::to_string(data.playerScore));
		data.scoreText.setOrigin(GetItemOrigin(data.scoreText, { 1.f, 0.f }));

		data.inputHintText.setFont(data.font);
		data.inputHintText.setCharacterSize(24);
		data.inputHintText.setFillColor(sf::Color::White);
		data.inputHintText.setString("Use arrow keys to move, ESC to pause");
		data.inputHintText.setOrigin(GetItemOrigin(data.inputHintText, { 1.f, 0.f }));

		data.startTimerText.setFont(data.font);
		data.startTimerText.setCharacterSize(24);
		data.startTimerText.setFillColor(sf::Color::Yellow);
		data.startTimerText.setOrigin(GetItemOrigin(data.startTimerText, { 1.f, 0.f }));

		data.backgroundCell.setSize(sf::Vector2f(CELL_SIZE - 1, CELL_SIZE - 1));
		data.backgroundCell.setFillColor(sf::Color(30, 30, 30));

		data.eatSound.setBuffer(data.eatBuffer);
		data.deathSound.setBuffer(data.deathBuffer);
		data.endSound.setBuffer(data.endBuffer);

		data.isSoundEnable = ((std::uint8_t)game.options & (std::uint8_t)GameOptions::SoundEnsbled) != (std::uint8_t)GameOptions::Empty;
		data.isMusicEnable = ((std::uint8_t)game.options & (std::uint8_t)GameOptions::MusicEnabled) != (std::uint8_t)GameOptions::Empty;

		if(data.isMusicEnable)
		{
			data.startMusic.play();
		}
	}

	void ShutdownGameStatePlaying(GameStatePlayingData& data, Game& game)
	{
	}

	void HandleGameStatePlayingWindowEvent(GameStatePlayingData& data, Game& game, const sf::Event& event)
	{
		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Escape)
			{
				PushGameState(game, GameStateType::ExitDialog, false);
			}
		}
	}

	void UpdateGameStatePlaying(GameStatePlayingData& data, Game& game, float timeDelta)
	{
		data.delayForStart += timeDelta;
		if (data.delayForStart < START_DELAY)
		{
			return;
		}
		data.startMusic.stop();

		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			if (data.snake.direction != Directions::Down)
			{
				data.snake.nextDirection = Directions::Up;
				data.snake.hasNextDirection = true;
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			if (data.snake.direction != Directions::Left)
			{
				data.snake.nextDirection = Directions::Right;
				data.snake.hasNextDirection = true;
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			if (data.snake.direction != Directions::Up)
			{
				data.snake.nextDirection = Directions::Down;
				data.snake.hasNextDirection = true;
			}
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			if (data.snake.direction != Directions::Right)
			{
				data.snake.nextDirection = Directions::Left;
				data.snake.hasNextDirection = true;
			}
		}

		UpdateSnake(data.snake, timeDelta, data.snakeSpeed);

		if (FindPlayerCollisionWithApple(data.snake.headPosition, data.apple))
		{
			RaiseSnake(data.snake);
			ResetAppleState(data.apple, data.snake);
			
			data.numEatenApples++;
			data.playerScore += data.pointsPerApple;
			data.scoreText.setString("Score: " + std::to_string(data.playerScore));

			if (data.isSoundEnable)
			{
				data.eatSound.play();
			}
		}

		if (data.snake.isDead)
		{
			if (data.isSoundEnable && (data.delayForEnd == 0.f))
			{
				data.deathSound.play();
				data.endSound.play();
			}
			
			data.delayForEnd += timeDelta;
			if (data.delayForEnd < END_DELAY)
			{
				return;
			}

			game.playerPointsAfterGame = data.playerScore;
			PushGameState(game, GameStateType::WriteNamePopUp, false);
		}
		
	}

	void DrawGameStatePlaying(GameStatePlayingData& data, Game& game, sf::RenderWindow& window)
	{
		for (int y = 0; y < GRID_HEIGHT; ++y)
		{
			for (int x = 0; x < GRID_WIDTH; ++x)
			{
				data.backgroundCell.setPosition(OFFSET_X + (x * CELL_SIZE), OFFSET_Y + (y * CELL_SIZE));
				window.draw(data.backgroundCell);
			}
		}		
		DrawSnake(data.snake, window);
		DrawApple(data.apple, window);
		
		sf::Vector2f viewSize = window.getView().getSize();
		data.inputHintText.setPosition(viewSize.x - 10.f, 10.f);
		window.draw(data.inputHintText);

		if (data.delayForStart < START_DELAY)
		{
			int secondsLeft = static_cast<int>(START_DELAY - data.delayForStart) + 1;
			data.startTimerText.setString(std::to_string(secondsLeft));
			data.startTimerText.setPosition(viewSize.x / 2.f, viewSize.y / 2.f + 200.f); // Центр экрана
			window.draw(data.startTimerText);
		}
		data.scoreText.setPosition(100.f, 10.f);
		window.draw(data.scoreText);
	}

	void ChangeDifficulty(GameStatePlayingData& data, Game& game)
	{
		switch (game.difficulty)
		{
		case GameDifficulty::Easy:
		{
			data.snakeSpeed = DIFF_SETTINGS[0].playerSpeed;
			data.pointsPerApple = DIFF_SETTINGS[0].pointsApple;
			break;
		}
		case GameDifficulty::Normal:
		{
			data.snakeSpeed = DIFF_SETTINGS[1].playerSpeed;
			data.pointsPerApple = DIFF_SETTINGS[1].pointsApple;
			break;
		}
		case GameDifficulty::Medium:
		{
			data.snakeSpeed = DIFF_SETTINGS[2].playerSpeed;
			data.pointsPerApple = DIFF_SETTINGS[2].pointsApple;
			break;
		}
		case GameDifficulty::Hard:
		{
			data.snakeSpeed = DIFF_SETTINGS[3].playerSpeed;
			data.pointsPerApple = DIFF_SETTINGS[3].pointsApple;
			break;
		}
		case GameDifficulty::Extreme:
		{
			data.snakeSpeed = DIFF_SETTINGS[4].playerSpeed;
			data.pointsPerApple = DIFF_SETTINGS[4].pointsApple;
			break;
		}
		default:
			break;
		}
	}
	
}
