#pragma once
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include "Menu.h"

namespace SnakeGame
{
	struct Game;

	struct GameStateMainMenuData
	{
		sf::Font font;

		sf::Music backgroundMusic;
		sf::SoundBuffer navigationBuffer;
		sf::Sound navigationSound;

		MenuItem startGameItem;
		MenuItem difficultyItem;
		MenuItem easyItem;
		MenuItem normalItem;
		MenuItem mediumItem;
		MenuItem hardItem;
		MenuItem extremeItem;

		MenuItem settingsItem;
		MenuItem settingsMusicEnabledItem;
		MenuItem settingsSoundEnabledItem;

		MenuItem exitGameItem;
		MenuItem yesItem;
		MenuItem noItem;
		
		MenuItem recordsTableItem;

		Menu menu;

		bool isSoundEnabled = false;
		bool isMusicEnabled = false;
	};

	void InitGameStateMainMenu(GameStateMainMenuData& data, Game& game);
	void ShutdownGameStateMainMenu(GameStateMainMenuData& data, Game& game);
	void HandleGameStateMainMenuWindowEvent(GameStateMainMenuData& data, Game& game, const sf::Event& event);
	void UpdateGameStateMainMenu(GameStateMainMenuData& data, Game& game, float timeDelta);
	void DrawGameStateMainMenu(GameStateMainMenuData& data, Game& game, sf::RenderWindow& window);
}
