#pragma once
#include <deque>
#include <SFML/Graphics.hpp>
#include "GameSettings.h"
#include "Math.h"

namespace SnakeGame
{
	enum Directions {Up = 0, Down, Left, Right, Empty};
	struct Snake
	{
		Position headPosition;
		float moveTimer = 0;
		Directions direction = Directions::Right;

		Directions nextDirection = Directions::Empty;
		bool hasNextDirection = false;

		sf::Sprite headSprite;
		sf::Sprite bodySprite;

		std::deque<sf::Vector2i> segments;
		bool isDead = false;
	};

	void InitSnake(Snake& snake, const sf::Texture& headTexture, const sf::Texture& bodyTexture);
	void UpdateSnake(Snake& snake, float timeDelta, float difficultySpeed);
	void RaiseSnake(Snake& snake);
	void ChangeDirectionSnake(Snake& snake, Directions newDir);
	void DrawSnake(Snake& snake, sf::RenderWindow& window);
	bool HasSnakeCollisionWithItSelf(Snake& snake, Directions nextDir);
	bool WillSnakeHitBorder(const Snake& snake, Directions nextDir);
	bool IsSnakeTookAllSpace(const Snake& snake);
}