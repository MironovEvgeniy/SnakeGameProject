#include "GameStateMainMenu.h"
#include "Game.h"
#include <assert.h>

namespace SnakeGame
{
	void InitGameStateMainMenu(GameStateMainMenuData& data, Game& game)
	{
		assert(data.font.loadFromFile(RESOURCES_PATH + "Fonts/Roboto-Regular.ttf"));
		assert(data.backgroundMusic.openFromFile(RESOURCES_PATH + "Sound/Clinthammer__Background_Music.wav"));
		assert(data.navigationBuffer.loadFromFile(RESOURCES_PATH + "Sound/Theevilsocks__menu-hover.wav"));

		data.menu.rootItem.hintText.setString("SssSsNake");
		data.menu.rootItem.hintText.setFont(data.font);
		data.menu.rootItem.hintText.setCharacterSize(48);
		data.menu.rootItem.hintText.setFillColor(sf::Color::Green);
		data.menu.rootItem.childrenOrientation = Orientation::Vertical;
		data.menu.rootItem.childrenAlignment = Alignment::Middle;
		data.menu.rootItem.childrenSpacing = 10.f;
		data.menu.rootItem.children.push_back(&data.startGameItem);
		data.menu.rootItem.children.push_back(&data.difficultyItem);
		data.menu.rootItem.children.push_back(&data.recordsTableItem);
		data.menu.rootItem.children.push_back(&data.settingsItem);
		data.menu.rootItem.children.push_back(&data.exitGameItem);

		data.startGameItem.text.setString("Start Game");
		data.startGameItem.text.setFont(data.font);
		data.startGameItem.text.setCharacterSize(24);

		data.difficultyItem.text.setString("Difficulty");
		data.difficultyItem.text.setFont(data.font);
		data.difficultyItem.text.setCharacterSize(24);
		data.difficultyItem.hintText.setString("Select Difficulty");
		data.difficultyItem.hintText.setFont(data.font);
		data.difficultyItem.hintText.setCharacterSize(48);
		data.difficultyItem.hintText.setFillColor(sf::Color::Green);
		data.difficultyItem.childrenOrientation = Orientation::Vertical;
		data.difficultyItem.childrenAlignment = Alignment::Middle;
		data.difficultyItem.childrenSpacing = 10.f;
		data.difficultyItem.children.push_back(&data.easyItem);
		data.difficultyItem.children.push_back(&data.normalItem);
		data.difficultyItem.children.push_back(&data.mediumItem);
		data.difficultyItem.children.push_back(&data.hardItem);
		data.difficultyItem.children.push_back(&data.extremeItem);

		data.easyItem.text.setString("Easy");
		data.easyItem.text.setFont(data.font);
		data.easyItem.text.setCharacterSize(24);

		data.normalItem.text.setString("Normal");
		data.normalItem.text.setFont(data.font);
		data.normalItem.text.setCharacterSize(24);

		data.mediumItem.text.setString("Medium");
		data.mediumItem.text.setFont(data.font);
		data.mediumItem.text.setCharacterSize(24);

		data.hardItem.text.setString("Hard");
		data.hardItem.text.setFont(data.font);
		data.hardItem.text.setCharacterSize(24);

		data.extremeItem.text.setString("Extreme");
		data.extremeItem.text.setFont(data.font);
		data.extremeItem.text.setCharacterSize(24);

		data.settingsItem.text.setString("Settings");
		data.settingsItem.text.setFont(data.font);
		data.settingsItem.text.setCharacterSize(24);
		data.settingsItem.hintText.setString("Settings");
		data.settingsItem.hintText.setFont(data.font);
		data.settingsItem.hintText.setCharacterSize(48);
		data.settingsItem.hintText.setFillColor(sf::Color::Green);
		data.settingsItem.childrenOrientation = Orientation::Vertical;
		data.settingsItem.childrenAlignment = Alignment::Middle;
		data.settingsItem.childrenSpacing = 10.f;
		data.settingsItem.children.push_back(&data.settingsMusicEnabledItem);
		data.settingsItem.children.push_back(&data.settingsSoundEnabledItem);

		data.settingsMusicEnabledItem.text.setString("Music: On/Off");
		data.settingsMusicEnabledItem.text.setFont(data.font);
		data.settingsMusicEnabledItem.text.setCharacterSize(24);

		data.settingsSoundEnabledItem.text.setString("Sounds: On/Off");
		data.settingsSoundEnabledItem.text.setFont(data.font);
		data.settingsSoundEnabledItem.text.setCharacterSize(24);

		data.exitGameItem.text.setString("Exit Game");
		data.exitGameItem.text.setFont(data.font);
		data.exitGameItem.text.setCharacterSize(24);
		data.exitGameItem.hintText.setString("Are you sure?");
		data.exitGameItem.hintText.setFont(data.font);
		data.exitGameItem.hintText.setCharacterSize(48);
		data.exitGameItem.hintText.setFillColor(sf::Color::Green);
		data.exitGameItem.childrenOrientation = Orientation::Horizontal;
		data.exitGameItem.childrenAlignment = Alignment::Middle;
		data.exitGameItem.childrenSpacing = 10.f;
		data.exitGameItem.children.push_back(&data.yesItem);
		data.exitGameItem.children.push_back(&data.noItem);

		data.yesItem.text.setString("Yes");
		data.yesItem.text.setFont(data.font);
		data.yesItem.text.setCharacterSize(24);

		data.noItem.text.setString("No");
		data.noItem.text.setFont(data.font);
		data.noItem.text.setCharacterSize(24);

		data.recordsTableItem.text.setString("Records");
		data.recordsTableItem.text.setFont(data.font);
		data.recordsTableItem.text.setCharacterSize(24);

		InitMenuItem(data.menu.rootItem);
		SelectMenuItem(data.menu, &data.startGameItem);

		data.navigationSound.setBuffer(data.navigationBuffer);

		data.isMusicEnabled = ((std::uint8_t)game.options & (std::uint8_t)GameOptions::MusicEnabled);
		data.isSoundEnabled = ((std::uint8_t)game.options & (std::uint8_t)GameOptions::SoundEnsbled);

		data.backgroundMusic.setLoop(true);
		if (data.isMusicEnabled)
		{
			data.backgroundMusic.play();
		}
	}

	void ShutdownGameStateMainMenu(GameStateMainMenuData& data, Game& game)
	{
	}

		void HandleGameStateMainMenuWindowEvent(GameStateMainMenuData& data, Game& game, const sf::Event& event)
		{
			if (!data.menu.selectedItem)
			{
				return;
			}

			if (event.type == sf::Event::KeyPressed)
			{
				if (event.key.code == sf::Keyboard::Escape)
				{
					CollapseSelectedItem(data.menu);
				}
				else if (event.key.code == sf::Keyboard::Enter)
				{
					if (data.menu.selectedItem == &data.startGameItem)
					{
						SwitchGameState(game, GameStateType::Playing);
					}
					else if (data.menu.selectedItem == &data.difficultyItem)
					{
						ExpandSelectedItem(data.menu);
					}
					else if (data.menu.selectedItem == &data.easyItem)
					{
						game.difficulty = GameDifficulty::Easy;
					}
					else if (data.menu.selectedItem == &data.normalItem)
					{
						game.difficulty = GameDifficulty::Normal;
					}
					else if (data.menu.selectedItem == &data.mediumItem)
					{
						game.difficulty = GameDifficulty::Medium;
					}
					else if (data.menu.selectedItem == &data.hardItem)
					{
						game.difficulty = GameDifficulty::Hard;
					}
					else if (data.menu.selectedItem == &data.extremeItem)
					{
						game.difficulty = GameDifficulty::Extreme;
					}
					else if (data.menu.selectedItem == &data.settingsItem)
					{
						ExpandSelectedItem(data.menu);
					}
					else if (data.menu.selectedItem == &data.settingsMusicEnabledItem)
					{
						game.options = (GameOptions)((std::uint8_t)game.options ^ (std::uint8_t)GameOptions::MusicEnabled);
						data.isMusicEnabled = ((std::uint8_t)game.options & (std::uint8_t)GameOptions::MusicEnabled);
						if (data.isMusicEnabled)
						{
							data.backgroundMusic.play();
						}
						else
						{
							data.backgroundMusic.stop();
						}
					}
					else if (data.menu.selectedItem == &data.settingsSoundEnabledItem)
					{
						game.options = (GameOptions)((std::uint8_t)game.options ^ (std::uint8_t)GameOptions::SoundEnsbled);
						data.isSoundEnabled = ((std::uint8_t)game.options & (std::uint8_t)GameOptions::SoundEnsbled);
					}
					else if (data.menu.selectedItem == &data.exitGameItem)
					{
						ExpandSelectedItem(data.menu);
					}
					else if (data.menu.selectedItem == &data.yesItem)
					{
						SwitchGameState(game, GameStateType::None);
					}
					else if (data.menu.selectedItem == &data.noItem)
					{
						CollapseSelectedItem(data.menu);
					}
					else if (data.menu.selectedItem == &data.recordsTableItem)
					{
						SwitchGameState(game, GameStateType::RecordsTable);;
					}
					else
					{
						ExpandSelectedItem(data.menu);
					}
				}

				Orientation orientation = data.menu.selectedItem->parent->childrenOrientation;
				if (orientation == Orientation::Vertical && event.key.code == sf::Keyboard::Up ||
					orientation == Orientation::Horizontal && event.key.code == sf::Keyboard::Left)
				{
					SelectPreviousMenuItem(data.menu);
					if (data.isSoundEnabled)
					{
						data.navigationSound.play();
					}
				}
				else if (orientation == Orientation::Vertical && event.key.code == sf::Keyboard::Down ||
					orientation == Orientation::Horizontal && event.key.code == sf::Keyboard::Right)
				{
					SelectNextMenuItem(data.menu);
					if (data.isSoundEnabled)
					{
						data.navigationSound.play();
					}
				}
			}
		}

	void UpdateGameStateMainMenu(GameStateMainMenuData& data, Game& game, float timeDelta)
	{
		bool easyResult = game.difficulty == GameDifficulty::Easy;
		data.easyItem.text.setFillColor(easyResult ? sf::Color::Green : sf::Color::White);

		bool normalResult = game.difficulty == GameDifficulty::Normal;
		data.normalItem.text.setFillColor(normalResult ? sf::Color::Green : sf::Color::White);

		bool mediumResult = game.difficulty == GameDifficulty::Medium;
		data.mediumItem.text.setFillColor(mediumResult ? sf::Color::Green : sf::Color::White);

		bool hardResult = game.difficulty == GameDifficulty::Hard;
		data.hardItem.text.setFillColor(hardResult ? sf::Color::Green : sf::Color::White);

		bool extremeResult = game.difficulty == GameDifficulty::Extreme;
		data.extremeItem.text.setFillColor(extremeResult ? sf::Color::Green : sf::Color::White);

		if (data.menu.selectedItem)
		{
			data.menu.selectedItem->text.setFillColor(sf::Color::Yellow);
		}

		bool isMusicEnable = ((std::uint8_t)game.options & (std::uint8_t)GameOptions::MusicEnabled) != (std::uint8_t)GameOptions::Empty;
		data.settingsMusicEnabledItem.text.setString("Music: " + std::string(isMusicEnable ? "On" : "Off"));

		bool isSoundEnable = ((std::uint8_t)game.options & (std::uint8_t)GameOptions::SoundEnsbled) != (std::uint8_t)GameOptions::Empty;
		data.settingsSoundEnabledItem.text.setString("Sound: " + std::string(isSoundEnable ? "On" : "Off"));
	}

	void DrawGameStateMainMenu(GameStateMainMenuData& data, Game& game, sf::RenderWindow& window)
	{
		sf::Vector2f viewSize = (sf::Vector2f)window.getSize();

		sf::Text* hintText = &GetCurrentMenuContext(data.menu)->hintText;
		hintText->setOrigin(GetItemOrigin(*hintText, { 0.5f, 0.f }));
		hintText->setPosition(viewSize.x / 2.f, 150.f);
		window.draw(*hintText);

		DrawMenu(data.menu, window, viewSize / 2.f, { 0.5f, 0.f });
	}

}
