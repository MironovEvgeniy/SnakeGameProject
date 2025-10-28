#pragma once
#include <SFML/Graphics.hpp>
#include <sstream>

namespace SnakeGame
{
	struct Game;

	struct GameStateRecordsTableData
	{
		sf::Font font;

		sf::RectangleShape background;
		sf::Text hintText;

		std::vector<sf::Text> recordsTableText;
	};

	void InitGameStateRecordsTable(GameStateRecordsTableData& data, Game& game);
	void ShutdownGameStateRecordsTable(GameStateRecordsTableData& data, Game& game);
	void HandleGameStateRecordsTableWindowEvent(GameStateRecordsTableData& data, Game& game, const sf::Event& event);
	void UpdateGameStateRecordsTable(GameStateRecordsTableData& data, Game& game, float timeDelta);
	void DrawGameStateRecordsTable(GameStateRecordsTableData& data, Game& game, sf::RenderWindow& window);
}

