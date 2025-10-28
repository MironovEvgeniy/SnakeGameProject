#pragma once
#include <SFML/Graphics.hpp>

#include<unordered_map>
#include "Snake.h"
#include "Apple.h"
#include "GameSettings.h"


namespace SnakeGame
{
	enum class GameOptions : std::uint8_t
	{
		MusicEnabled = 1 << 0,
		SoundEnsbled = 1 << 1,

		Default = MusicEnabled | SoundEnsbled,
		Empty = 0
	};

	enum class GameDifficulty : std::uint8_t
	{
		Easy = 1,
		Normal,
		Medium,
		Hard,
		Extreme
	};

	enum class GameStateType
	{
		None = 0,
		MainMenu,
		Playing,
		GameOver,
		RecordsTable,
		ExitDialog,
		WriteNamePopUp,
	};

	struct GameState
	{
		GameStateType type = GameStateType::None;
		void* data = nullptr;
		bool isExclusivelyVisible = false;
	};

	enum class GameStateChangeType
	{
		None,
		Push,
		Pop,
		Switch
	};

	struct Game
	{
		std::vector<GameState> gameStateStack;
		GameStateChangeType gameStateChangeType = GameStateChangeType::None;
		GameStateType pendingGameStateType = GameStateType::None;
		bool pendingGameStateIsExclusivelyVisible = false;

		GameOptions options = GameOptions::Default;
		GameDifficulty difficulty = GameDifficulty::Easy;

		std::unordered_map<std::string, int> recordsTable;
		std::multimap<int, std::string>sortedRecordsTable;

		int playerPointsAfterGame = 0;
		std::string currentPlayerName = "XYZ";
	};

	void InitGame(Game& game);
	void HandleWindowEvents(Game& game, sf::RenderWindow& window);
	bool UpdateGame(Game& game, float timeDelta);
	void DrawGame(Game& game, sf::RenderWindow& window);
	void ShutdownGame(Game& game);

	void PushGameState(Game& game, GameStateType stateType, bool isExclusivelyVisible);
	void PopGameState(Game& game);
	void SwitchGameState(Game& game, GameStateType newState);

	void InitGameState(Game& game, GameState& state);
	void ShutdownGameState(Game& game, GameState& state);
	void HandleWindowEventGameState(Game& game, GameState& state, sf::Event& event);
	void UpdateGameState(Game& game, GameState& state, float timeDelta);
	void DrawGameState(Game& game, GameState& state, sf::RenderWindow& window);
}