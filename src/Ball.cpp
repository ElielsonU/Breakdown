#include "Ball.hpp"
#include <SFML/Audio.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <random>

const  sf::Vector2f ballMovementSpeed(200, 275);
const sf::SoundBuffer buffer("assets/simple-colision.wav");
sf::Sound colisionSound(buffer);

Ball::Ball(float radius, sf::Vector2f initialPosition):
    mCircle(radius),
    movementSpeed(ballMovementSpeed)
{
    std::random_device device;
    std::mt19937 rng(device());
    std::uniform_int_distribution<int> distribution(
        -initialPosition.x/2,
        initialPosition.x/2
    );
    float random = distribution(rng);
    if (random < 0) invertXAxis();
    mCircle.setPosition({
        initialPosition.x + random,
        initialPosition.y
    });
}

void Ball::draw(sf::RenderWindow& window)
{
    window.draw(mCircle);
}

void Ball::invertXAxis()
{
    movementSpeed = {-movementSpeed.x, movementSpeed.y};
}

void Ball::invertYAxis()
{
    movementSpeed = {movementSpeed.x, -movementSpeed.y};
}

void Ball::move(float deltaTime)
{
    mCircle.move({
        movementSpeed.x*deltaTime,
        movementSpeed.y*deltaTime
    });
}

sf::FloatRect Ball::getBounds() const
{
    return mCircle.getGlobalBounds();
};

void Ball::checkBounce(float windowWidth)
{
    sf::FloatRect ballRect = mCircle.getGlobalBounds();
    if (ballRect.position.y <= 0)
    {
        colisionSound.play();
        invertYAxis();
    }
    if (ballRect.position.x <= 0 || ballRect.position.x + ballRect.size.x >= windowWidth)
    {
        colisionSound.play();
        invertXAxis();
    }
}

bool Ball::checkOutWindow(float windowHeight)
{
    sf::Rect<float> circleRect = getBounds();
    return circleRect.position.y + circleRect.size.y >= windowHeight;
}

void Ball::accelerate()
{
    movementSpeed = sf::Vector2f(
        movementSpeed.x,
        movementSpeed.y * 1.008
    );
}

bool Ball::isGoingDownNow()
{
    return movementSpeed.y < 0;
}

float Ball::getMovementSpeedX()
{
    return movementSpeed.x;
}
