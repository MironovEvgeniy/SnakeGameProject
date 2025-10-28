#pragma once
#include "Menu.h"
#include <SFML/Graphics.hpp>

namespace SnakeGame
{
   struct Game;

   struct GameStatePopUpWriteNameData
   {
      sf::Font font;
      int playerScore = 0;

      bool isEnteringName = false;          
      std::string playerName;              
      sf::Text nameInputText;
     
      sf::RectangleShape backgroundPopUp;

      MenuItem noItem;
      MenuItem yesItem;
      Menu menu;   
   };

   void InitGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game);
   void ShutdownGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game);
   void HandleGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game, const sf::Event& event);
   void UpdateGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game, float timeDelta);
   void DrawGameStatePopUpWriteName(GameStatePopUpWriteNameData& data, Game& game, sf::RenderWindow& window);
}