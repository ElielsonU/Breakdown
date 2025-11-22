#include "BricksWall.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Audio.hpp>
#include <random>

const sf::Vector2f bricksDimension(50, 12);
const sf::Vector2i gridDistribution(6, 2);
const sf::SoundBuffer buffer("assets/brick-broke.wav");
sf::Sound brickBrokeSound(buffer);
const int spaceBetween = 5;


BricksWall::BricksWall(float windowWidth): 
    mBricks()
{
    float wallWidth = (bricksDimension.x + spaceBetween) * gridDistribution.x;
    
    sf::Vector2f initialPosition(
        windowWidth/2.0 - wallWidth/2.0,
        10
    );
    
    for (int line = 0; line < gridDistribution.y; line++)
        for (int column = 0; column < gridDistribution.x; column++)
        {
            mBricks.emplace_back(bricksDimension);
            mBricks.back().setPosition({
                initialPosition.x + (bricksDimension.x + spaceBetween)*column,
                initialPosition.y + (bricksDimension.y + spaceBetween)*line
            });
        }
}

void BricksWall::draw(sf::RenderWindow &window)
{
    for (sf::RectangleShape &brick: mBricks) window.draw(brick);
}

bool BricksWall::isEmpty()
{
    return mBricks.empty();
}

void BricksWall::checkCollision(Ball& ball)
{
    for (auto brick = mBricks.begin(); brick != mBricks.end(); brick++)
        if (brick->getGlobalBounds().findIntersection(ball.getBounds()))
        {
            mBricks.erase(brick);
            ball.invertYAxis();
            std::random_device device;
            std::mt19937 rng(device());
            std::uniform_int_distribution<int> distribution(0, 1);
            if (distribution(rng) < 1) ball.invertXAxis();
            ball.accelerate();
            brickBrokeSound.play();
            break;
        }
}
