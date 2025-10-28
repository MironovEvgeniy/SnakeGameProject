#include "Snake.h"
namespace SnakeGame
{
	void InitSnake(Snake& snake, const sf::Texture& headTexture, const sf::Texture& bodyTexture)
	{
		snake.headPosition.x = GRID_WIDTH / 2;
		snake.headPosition.y = GRID_HEIGHT / 2;
		snake.moveTimer = 0;
		snake.direction = Directions::Right;
		snake.isDead = false;
		snake.segments.clear();

		snake.segments.push_back({ snake.headPosition.x, snake.headPosition.y });
		snake.segments.push_back({ snake.headPosition.x - 1, snake.headPosition.y });
		snake.segments.push_back({ snake.headPosition.x - 2, snake.headPosition.y });

		snake.headSprite.setTexture(headTexture);
		snake.headSprite.setOrigin(GetItemOrigin(snake.headSprite, sf::Vector2f{ 0.5f, 0.5f }));
		snake.headSprite.setScale(GetSpriteScale(snake.headSprite, { SNAKE_CELL_SIZE, SNAKE_CELL_SIZE }));

		snake.bodySprite.setTexture(bodyTexture);
		snake.bodySprite.setOrigin(GetItemOrigin(snake.bodySprite, sf::Vector2f{ 0.5f, 0.5f }));
		snake.bodySprite.setScale(GetSpriteScale(snake.bodySprite, { SNAKE_CELL_SIZE, SNAKE_CELL_SIZE }));
	}

		void UpdateSnake(Snake& snake, float timeDelta, float difficultySpeed)
		{
			snake.moveTimer += timeDelta;
			if (snake.moveTimer < difficultySpeed)
			{
				return;
			}
			snake.moveTimer = 0;

			if (snake.hasNextDirection)
			{
				snake.direction = snake.nextDirection;
				snake.hasNextDirection = false;
			}

			if (WillSnakeHitBorder(snake, snake.direction))
			{
				snake.isDead = true;
				return;
			}

			if (HasSnakeCollisionWithItSelf(snake, snake.direction))
			{
				snake.isDead = true;
				return;
			}

			sf::Vector2i newHead = snake.segments.front();
			switch (snake.direction)
			{
			case Directions::Up: 
				newHead.y -= 1;
				snake.headSprite.setRotation(270);
				break;
			case Directions::Down:  
				newHead.y += 1; 
				snake.headSprite.setRotation(90);
				break;
			case Directions::Left:  
				newHead.x -= 1;
				snake.headSprite.setRotation(180);
				break;
			case Directions::Right: 
				newHead.x += 1;
				snake.headSprite.setRotation(0);
				break;
			}

			snake.segments.push_front(newHead);
			snake.headPosition.x = newHead.x;
			snake.headPosition.y = newHead.y;
			snake.segments.pop_back();

			if (IsSnakeTookAllSpace(snake))
			{
				snake.isDead = true;
				return;
			}
		}

	void RaiseSnake(Snake& snake)
	{
		snake.segments.push_back(snake.segments.back());
	}

	void ChangeDirectionSnake(Snake& snake, Directions newDir)
	{
		if ((snake.direction == Directions::Up && newDir == Directions::Down) ||
			(snake.direction == Directions::Right && newDir == Directions::Left) ||
			(snake.direction == Directions::Down && newDir == Directions::Up) ||
			(snake.direction == Directions::Left && newDir == Directions::Right))
		{
			return;
		}
		snake.direction = newDir;
	}

	void DrawSnake(Snake& snake, sf::RenderWindow& window)
	{
		for (size_t i = 0; i < snake.segments.size(); ++i)
		{
			sf::Vector2f pos(OFFSET_X + snake.segments[i].x * SNAKE_CELL_SIZE, OFFSET_Y + snake.segments[i].y * SNAKE_CELL_SIZE);
			if (i == 0) 
			{
				snake.headSprite.setPosition(pos.x + CELL_SIZE / 2.f, pos.y + CELL_SIZE / 2.f);
				window.draw(snake.headSprite);
			}
			else // тело
			{
				snake.bodySprite.setPosition(pos.x + CELL_SIZE / 2.f, pos.y + CELL_SIZE / 2.f);
				window.draw(snake.bodySprite);
			}
		}
	}

	bool HasSnakeCollisionWithItSelf(Snake& snake, Directions nextDir)
	{
		if (snake.segments.size() < 4)
			return false;

		sf::Vector2i head = snake.segments.front();
		switch (nextDir)
		{
		case Directions::Up:    head.y -= 1; break;
		case Directions::Down:  head.y += 1; break;
		case Directions::Left:  head.x -= 1; break;
		case Directions::Right: head.x += 1; break;
		}

		for (auto& seg : snake.segments)
		{
			if (seg == head)
			{
				return true;
			}
		}
		return false;
	}

	bool WillSnakeHitBorder(const Snake& snake, Directions nextDir)
	{
		sf::Vector2i head = snake.segments.front();
		switch (nextDir)
		{
		case Directions::Up:    head.y -= 1; break;
		case Directions::Down:  head.y += 1; break;
		case Directions::Left:  head.x -= 1; break;
		case Directions::Right: head.x += 1; break;
		}
		return head.x < 0 || head.x >= GRID_WIDTH || head.y < 0 || head.y >= GRID_HEIGHT;
	}

	bool IsSnakeTookAllSpace(const Snake& snake)
	{
		return snake.segments.size() >= GRID_WIDTH * GRID_HEIGHT;
	}
}
