#include "GameStatePopUpWriteName.h"
#include "SaveRecords.h"
#include <assert.h>
#include "Game.h"

namespace SnakeGame
{
	void InitGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game)
	{
		assert(data.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"));

		data.menu.rootItem.hintText.setString("You want to enter your name?");
		data.menu.rootItem.hintText.setFont(data.font);
		data.menu.rootItem.hintText.setCharacterSize(48);
		data.menu.rootItem.hintText.setFillColor(sf::Color::Red);
		data.menu.rootItem.childrenOrientation = Orientation::Vertical;
		data.menu.rootItem.childrenAlignment = Alignment::Middle;
		data.menu.rootItem.childrenSpacing = 10.f;

		data.menu.rootItem.children.push_back(&data.noItem);
		data.menu.rootItem.children.push_back(&data.yesItem);

		data.noItem.text.setString("No");
		data.noItem.text.setFont(data.font);
		data.noItem.text.setCharacterSize(24);

		data.yesItem.text.setString("Yes");
		data.yesItem.text.setFont(data.font);
		data.yesItem.text.setCharacterSize(24);

		data.backgroundPopUp.setFillColor(sf::Color(0, 0, 0));

		data.nameInputText.setFont(data.font);
		data.nameInputText.setCharacterSize(32);
		data.nameInputText.setFillColor(sf::Color::White);
		data.nameInputText.setString("");

		InitMenuItem(data.menu.rootItem);
		SelectMenuItem(data.menu, &data.noItem);
	}

	void ShutdownGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game)
	{
	}

	void HandleGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game, const sf::Event& event)
	{
		if (data.isEnteringName)
		{
			if (event.type == sf::Event::TextEntered)
			{
				if (event.text.unicode == '\b') // Backspace
				{
					if (!data.playerName.empty())
					{
						data.playerName.pop_back();
					}
				}
				else if (event.text.unicode == '\r' || event.text.unicode == '\n')
				{
					if (!data.playerName.empty())
					{
						game.recordsTable[data.playerName] = game.playerPointsAfterGame;
						game.currentPlayerName = data.playerName;
						SerializeGame(game);
						SwitchGameState(game, GameStateType::GameOver);
					}					
				}
				else if (event.text.unicode >= 32 && event.text.unicode <= 126)
				{
					if (data.playerName.size() < 12)
					{
						data.playerName += static_cast<char>(event.text.unicode);
					}
				}

				data.nameInputText.setString("Enter your name: " + data.playerName + "_");
			}
			return;
		}


		if (!data.menu.selectedItem)
		{
			return;
		}

		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Enter)
			{
				if (data.menu.selectedItem == &data.noItem)
				{
					SwitchGameState(game, GameStateType::GameOver);
				}
				else if (data.menu.selectedItem == &data.yesItem)
				{
					data.isEnteringName = true;
					data.menu.rootItem.children.clear();
					data.menu.rootItem.hintText.setString("Type your name:");
					data.nameInputText.setString("Enter your name: ");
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

	void UpdateGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game, float timeDelta)
	{
	}

	void DrawGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game, sf::RenderWindow& window)
	{
		sf::Vector2f viewSize = window.getView().getSize();
		data.backgroundPopUp.setSize(viewSize);
		window.draw(data.backgroundPopUp);

		sf::Text* hintText = &GetCurrentMenuContext(data.menu)->hintText;
		hintText->setOrigin(GetItemOrigin(*hintText, { 0.5f, 0.f }));
		hintText->setPosition(viewSize.x / 2.f, 50.f);
		window.draw(*hintText);

		if (data.isEnteringName)
		{
			data.nameInputText.setOrigin(GetItemOrigin(data.nameInputText, { 0.5f, 0.f }));
			data.nameInputText.setPosition(viewSize.x / 2.f, viewSize.y / 2.f);
			window.draw(data.nameInputText);
		}
		else
		{
			DrawMenu(data.menu, window, viewSize / 2.f, { 0.5f, 0.f });
		}
	}
}