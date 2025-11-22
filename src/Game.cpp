#include "Game.hpp"
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Window.hpp>

constexpr float deltaTime = 1.0 / 60.0;
sf::Clock deltaClock;

const sf::VideoMode resolution({400, 500});
const std::string title = "Breakdown!";

const float ballRadius = 10;
const sf::Vector2f ballInitialPosition(
    resolution.size.x/2.0 - ballRadius/2.0,
    resolution.size.y/2.0 - ballRadius/2.0
);

void Game::processEvents()
{
    while(std::optional<sf::Event> event = mWindow.pollEvent())
    {        
        sf::Event& actualEvent = *event;
        if (event->is<sf::Event::Closed>())
        {
            mWindow.close();
            break;
        }
        
        if (event->is<sf::Event::KeyPressed>() || event->is<sf::Event::KeyReleased>())
        {
            mPlayer.processEvent(actualEvent);
        }
    }
}

void Game::update()
{
    mBall.move(deltaTime);
    mBall.checkBounce(mWindow.getSize().x);
    mPlayer.move(deltaTime);
    mPlayer.checkCollision(mBall);
    mBrickWall.checkCollision(mBall);
    if(mBall.checkOutWindow(mWindow.getSize().y) || mBrickWall.isEmpty()) mWindow.close();
}

void Game::render()
{
    mWindow.clear();
    mBall.draw(mWindow);
    mBrickWall.draw(mWindow);
    mPlayer.draw(mWindow);  
    mWindow.display();
}

Game::Game(): 
    mWindow(resolution, title, sf::Style::Close),
    mPlayer(mWindow.getSize()),
    mBall(ballRadius, ballInitialPosition),
    mBrickWall(mWindow.getSize().x)
{
    mWindow.setFramerateLimit(60);
}

void Game::run()
{
    while (mWindow.isOpen())
    {
        sf::Time time = deltaClock.restart();
        processEvents();
        update();
        render();
    }
}