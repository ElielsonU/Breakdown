#pragma once

#include "Ball.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <vector>

class BricksWall
{
    std::vector<sf::RectangleShape> mBricks;
    
public:
    void draw(sf::RenderWindow &window);
    void checkCollision(Ball &ball);
    bool isEmpty();
    BricksWall(float windowWidth);
};