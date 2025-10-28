#include "GameStateGameOver.h"
#include <assert.h>
#include "Game.h"
#include "SaveRecords.h"

namespace SnakeGame
{
	void InitGameStateGameOver(GameStateGameOverData& data, Game& game)
	{
		assert(data.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"));

		data.timeSinceGameOver = 0.f;

		data.menu.rootItem.hintText.setString("Your record: " + std::to_string(game.playerPointsAfterGame));
		data.menu.rootItem.hintText.setFont(data.font);
		data.menu.rootItem.hintText.setCharacterSize(48);
		data.menu.rootItem.hintText.setFillColor(sf::Color::Green);
		data.menu.rootItem.childrenOrientation = Orientation::Horizontal;
		data.menu.rootItem.childrenAlignment = Alignment::Max;
		data.menu.rootItem.childrenSpacing = 30.f;

		data.menu.rootItem.children.push_back(&data.newGameItem);
		data.menu.rootItem.children.push_back(&data.mainMenuItem);

		data.newGameItem.text.setString("Restart Game");
		data.newGameItem.text.setFont(data.font);
		data.newGameItem.text.setCharacterSize(24);

		data.mainMenuItem.text.setString("Main Menu");
		data.mainMenuItem.text.setFont(data.font);
		data.mainMenuItem.text.setCharacterSize(24);

		data.backgroundGameOver.setFillColor(sf::Color(0, 0, 0));
		
		InitMenuItem(data.menu.rootItem);
		SelectMenuItem(data.menu, &data.newGameItem);

		game.recordsTable[game.currentPlayerName] = std::max(game.recordsTable[game.currentPlayerName], game.playerPointsAfterGame);
		SortRecords(game);
	}

	void ShutdownGameStateGameOver(GameStateGameOverData& data, Game& game)
	{
	}

	void HandleGameStateGameOverWindowEvent(GameStateGameOverData& data, Game& game, const sf::Event& event)
	{
		if (!data.menu.selectedItem)
		{
			return;
		}

		if (event.type == sf::Event::KeyPressed)
		{
			 if (event.key.code == sf::Keyboard::Enter)
			 {
				if (data.menu.selectedItem == &data.newGameItem)
				{
					SwitchGameState(game, GameStateType::Playing);
				}
				else if (data.menu.selectedItem == &data.mainMenuItem)
				{
					SwitchGameState(game, GameStateType::MainMenu);;
				}
			 }

			Orientation orientation = data.menu.selectedItem->parent->childrenOrientation;
			if (orientation == Orientation::Vertical && event.key.code == sf::Keyboard::Up ||
				orientation == Orientation::Horizontal && event.key.code == sf::Keyboard::Left)
			{
				SelectPreviousMenuItem(data.menu);
			}
			else if (orientation == Orientation::Vertical && event.key.code == sf::Keyboard::Down ||
				orientation == Orientation::Horizontal && event.key.code == sf::Keyboard::Right)
			{
				SelectNextMenuItem(data.menu);
			}
		}
	}

	void UpdateGameStateGameOver(GameStateGameOverData& data, Game& game, float timeDelta)
	{
		data.recordsTableTexts.clear();
		auto it = game.sortedRecordsTable.rbegin();

		for (int i = 0; i < MAX_RT_SIZE_GAME_OVER && it != game.sortedRecordsTable.rend(); ++i, ++it)
		{
			data.recordsTableTexts.emplace_back(); // Create text in place
			sf::Text& text = data.recordsTableTexts.back();
			std::stringstream sstream;
			sstream << i + 1 << ". " << it->second << ": " << it->first;
			text.setString(sstream.str());
			text.setFont(data.font);
			text.setCharacterSize(24);
			text.setOrigin(GetItemOrigin(text, { 0.5f, 0.f }));

			if (it->second == game.currentPlayerName)
			{
				text.setFillColor(sf::Color::Green);
			}
			else
			{
				text.setFillColor(sf::Color::White);
			}
		}

	}

	void DrawGameStateGameOver(GameStateGameOverData& data, Game& game, sf::RenderWindow& window)
	{
		sf::Vector2f viewSize = window.getView().getSize();
		data.backgroundGameOver.setSize(viewSize);
		window.draw(data.backgroundGameOver);

		int i = 1;
		for (auto& item : data.recordsTableTexts)
		{
			item.setPosition(viewSize.x / 2.f, 200.f + i * 20.f);
			window.draw(item);
			++i;
		}

		sf::Text* hintText = &GetCurrentMenuContext(data.menu)->hintText;
		hintText->setOrigin(GetItemOrigin(*hintText, { 0.5f, 0.f }));
		hintText->setPosition(viewSize.x / 2.f, 50.f);
		window.draw(*hintText);

		DrawMenu(data.menu, window, sf::Vector2f(viewSize.x / 2.f, (viewSize.y / 2.f) + 200.f), { 0.5f, 0.f });
	}
}
