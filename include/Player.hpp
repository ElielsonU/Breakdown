#pragma once

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>

class Ball;

class Player
{
    sf::RectangleShape mPaddle;
    float movementSpeed;
    void processKeyEvent(sf::Keyboard::Scancode code, bool isPressing);

public:
    void move(float deltaTime);
    void draw(sf::RenderWindow &window);
    void processEvent(sf::Event &event);
    void checkCollision(Ball &ball);
    Player(sf::Vector2u windowSize);
};