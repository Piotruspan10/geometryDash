#pragma once

#include <SFML/Graphics.hpp>
#include <vector>

std::vector<sf::Vector2f> getPointsOfHitbox(const sf::ConvexShape& shape);
bool checkCollision(const sf::ConvexShape& first, const sf::ConvexShape& second);
void makeIntoBox(sf::Vector2f size, sf::ConvexShape& shape);