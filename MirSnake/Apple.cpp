#include "Apple.h"
#include "Snake.h"
#include <cstdlib>
#include <assert.h>

namespace SnakeGame
{
	void InitApple(Apple& apple, const sf::Texture& texture)
	{
		apple.sprite.setTexture(texture);
		apple.sprite.setOrigin(GetItemOrigin(apple.sprite, sf::Vector2f{ 0.5f, 0.5f }));
		apple.sprite.setScale(GetSpriteScale(apple.sprite, { APPLE_SIZE, APPLE_SIZE }));
	}

	void ResetAppleState(Apple& apple, Snake& snake)
	{
		bool goodPosition = false;
		while (!goodPosition)
		{
			apple.position.x = rand() % GRID_WIDTH;
			apple.position.y = rand() % GRID_HEIGHT;

			goodPosition = true;

			for (const auto& seg : snake.segments)
			{
				if (seg.x == apple.position.x && seg.y == apple.position.y)
				{
					goodPosition = false;
					break;
				}
			}
		}	
	}

	void DrawApple(Apple& apple, sf::RenderWindow& window)
	{
		sf::Vector2f pos(OFFSET_X + apple.position.x * CELL_SIZE, OFFSET_Y + apple.position.y * CELL_SIZE);

		apple.sprite.setPosition(pos.x + CELL_SIZE / 2.f, pos.y + CELL_SIZE / 2.f);
		window.draw(apple.sprite);
	}

	bool FindPlayerCollisionWithApple(const Vector2D& playerPosition, Apple& apple)
	{
		return playerPosition.x == apple.position.x && playerPosition.y == apple.position.y;
	}	
}
