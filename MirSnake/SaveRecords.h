#pragma once
#include "Game.h"
#include <string>

namespace SnakeGame
{
   struct Game;

   bool SerializeGame(const Game& game);
   bool DeserializeGame(Game& game);
   void SortRecords(Game& game);
}