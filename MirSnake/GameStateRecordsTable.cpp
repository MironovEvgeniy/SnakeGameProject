#include "GameStateRecordsTable.h"
#include "Game.h"
#include "SaveRecords.h"
#include <assert.h>

namespace SnakeGame
{
	void InitGameStateRecordsTable(GameStateRecordsTableData& data, Game& game)
	{
		assert(data.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"));

		data.hintText.setString("Records");
		data.hintText.setFont(data.font);
		data.hintText.setCharacterSize(48);
		data.hintText.setFillColor(sf::Color::Green);
		data.hintText.setOrigin(GetItemOrigin(data.hintText, { 0.5f, 0.5f }));

		data.background.setFillColor(sf::Color(0, 0, 0));

		SortRecords(game);
	}

	void ShutdownGameStateRecordsTable(GameStateRecordsTableData& data, Game& game)
	{
	}

	void HandleGameStateRecordsTableWindowEvent(GameStateRecordsTableData& data, Game& game, const sf::Event& event)
	{
		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Escape)
			{
				SwitchGameState(game, GameStateType::MainMenu);
			}
		}
	}

	void UpdateGameStateRecordsTable(GameStateRecordsTableData& data, Game& game, float timeDelta)
	{
		data.recordsTableText.clear();
		auto it = game.sortedRecordsTable.rbegin();

		for (int i = 0; i < MAX_RT_SIZE_REC_TABLE && it != game.sortedRecordsTable.rend(); ++i, ++it)
		{
			data.recordsTableText.emplace_back(); // Create text in place
			sf::Text& text = data.recordsTableText.back();
			// We can use streams for writing into string and reading from it
			std::stringstream sstream;
			sstream << i + 1 << ". " << it->second << ": " << it->first;
			text.setString(sstream.str());
			text.setFont(data.font);
			text.setCharacterSize(24);
			text.setOrigin(GetItemOrigin(text, { 0.5f, 0.f }));
		}
	}

	void DrawGameStateRecordsTable(GameStateRecordsTableData& data, Game& game, sf::RenderWindow& window)
	{
		sf::Vector2f windowSize = (sf::Vector2f)window.getSize();

		data.background.setSize(windowSize);
		window.draw(data.background);

		data.hintText.setPosition(windowSize.x / 2.f, windowSize.y / 2.f - 50.f);
		window.draw(data.hintText);

		int i = 0;
		for (auto& item : data.recordsTableText)
		{
			item.setPosition(windowSize.x / 2.f, (windowSize.y / 2.f - 20.f) + i * 25.f);
			window.draw(item);
			++i;
		}
	}
}

