#pragma once
#include <SFML/Graphics.hpp>
#include "GameSettings.h"
#include "Math.h"

namespace SnakeGame
{
	struct Snake;

	struct Apple
	{
		Position position;
		sf::Color color = sf::Color::Red;

		sf::Sprite sprite;
	};

	void InitApple(Apple& apple, const sf::Texture& texture);
	void ResetAppleState(Apple& apple, Snake& snake);
	void DrawApple(Apple& apple, sf::RenderWindow& window);
	bool FindPlayerCollisionWithApple(const Vector2D& playerPosition,Apple& apple);
}