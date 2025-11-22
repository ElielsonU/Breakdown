#include "Player.hpp"
#include "Ball.hpp"
#include <SFML/Audio.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <optional>
    
const float playerMovementSpeed = 450;
const sf::Vector2f playerDimension(100, 12);
const sf::SoundBuffer buffer("assets/simple-colision.wav");
sf::Sound colisionPaddleSound(buffer);

void Player::processKeyEvent(sf::Keyboard::Scancode code, bool isPressing)
{
    switch (code)
    {
        case sf::Keyboard::Scancode::A:
            movementSpeed = isPressing ? -playerMovementSpeed : 0;
            break;
        
        case sf::Keyboard::Scancode::D:
            movementSpeed = isPressing ? playerMovementSpeed : 0;
            break;
        default:
            break;
    }
}

void Player::move(float deltaTime)
{
    mPaddle.move({movementSpeed * deltaTime, 0});
};

void Player::processEvent(sf::Event& event)
{
    std::optional keyPressed = event.getIf<sf::Event::KeyPressed>();
    if (keyPressed.value())
    {
        return processKeyEvent(keyPressed.value()->scancode, true);
    }

    std::optional keyReleased = event.getIf<sf::Event::KeyReleased>();
    if (keyReleased.value())
        return processKeyEvent(keyReleased.value()->scancode, false);
    
};

void Player::checkCollision(Ball &ball)
{
    if (mPaddle.getGlobalBounds().findIntersection(ball.getBounds()) && !ball.isGoingDownNow())
    {    
        ball.invertYAxis();
        bool ballDirection = ball.getMovementSpeedX() < 0;
        bool playerDirection = movementSpeed < 0;
        if (movementSpeed &&  ballDirection != playerDirection) 
        {
            ball.invertXAxis();
            colisionPaddleSound.play();
        }
    }    
};

void Player::draw(sf::RenderWindow &window)
{
    window.draw(mPaddle);
}

Player::Player(sf::Vector2u windowSize): 
    movementSpeed(0),
    mPaddle(playerDimension)
{
    mPaddle.setPosition(sf::Vector2f(
        windowSize.x/2.0 - playerDimension.x/2.0,
        windowSize.y - playerDimension.y - 30
    ));
};