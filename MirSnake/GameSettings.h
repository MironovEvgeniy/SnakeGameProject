#pragma once
#include <string>

namespace SnakeGame
{
	struct DifficultySettings
	{
		float playerSpeed;
		int pointsApple;
	};

	const DifficultySettings DIFF_SETTINGS[] =
	{
		{0.3f, 5},   //Easy
		{0.15f, 10},  //Normal
		{0.09f, 15}, //Medium
		{0.06f, 20},  //Hard
		{0.03f, 30}  //Extreme
	};

	const std::string RESOURCES_PATH = "Resources/";
	const std::string RECORDS_TABLE_FILE = RESOURCES_PATH + "table.txt";

	const unsigned int SCREEN_WIDTH = 800;
	const unsigned int SCREEN_HEIGHT = 600;

	const int CELL_SIZE = 20;
	const int GRID_WIDTH = 30;
	const int GRID_HEIGHT = 20;
	const float FIELD_WIDTH = GRID_WIDTH * CELL_SIZE;
	const float FIELD_HEIGHT = GRID_HEIGHT * CELL_SIZE;
	const float OFFSET_X = (SCREEN_WIDTH - FIELD_WIDTH) / 2.f;
	const float OFFSET_Y = (SCREEN_HEIGHT - FIELD_HEIGHT) / 2.f;

	const int SNAKE_CELL_SIZE = CELL_SIZE;
	const int SNAKE_START_X = GRID_WIDTH / 2;
	const int SNAKE_START_Y = GRID_HEIGHT / 2;

	const int MAX_RT_SIZE_GAME_OVER = 5;
	const int MAX_RT_SIZE_REC_TABLE = 10;

	const int APPLE_SIZE = CELL_SIZE;

	const float START_DELAY = 3.f;
	const float END_DELAY = 1.f;
}

