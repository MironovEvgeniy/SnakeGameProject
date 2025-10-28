#pragma once
#include<SFML/Graphics.hpp>

namespace SnakeGame
{
	struct Vector2D
	{
		int x = 0;
		int y = 0;
	};

	Vector2D operator+(const Vector2D& lhs, const Vector2D& rhs);
	typedef Vector2D Position;

	sf::Vector2f OurVectorToSf(const Vector2D& v);
	sf::Vector2f GetSpriteScale(const sf::Sprite& sprite, const Vector2D& desiredSize);
	sf::Vector2f GetItemOrigin(const sf::Sprite& sprite, const Vector2D& relativePosition);
	sf::Vector2f GetItemOrigin(const sf::Text& text, const sf::Vector2f& relativePosition);
	sf::Vector2f GetItemOrigin(const sf::Sprite& sprite, const sf::Vector2f& relativePosition);
	
	enum class Orientation
	{
		Horizontal,
		Vertical
	};

	enum class Alignment
	{
		Min, 
		Middle,
		Max 
	};

	void DrawItemsList(sf::RenderWindow& window, const std::vector<sf::Text*>& items, float spacing, Orientation orientation, Alignment alignment, const sf::Vector2f& position, const sf::Vector2f& origin);
	bool IsPointInRect(Vector2D point, Vector2D rectTL, Vector2D rectBR);
}

