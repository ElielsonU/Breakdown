#pragma once

#include <SFML/Graphics.hpp>
#include "BricksWall.hpp"
#include "Player.hpp"

class Game
{
    sf::RenderWindow mWindow;
    Player mPlayer;
    BricksWall mBrickWall;
    Ball mBall;
    
    void processEvents();
    void update();
    void render();
    
public:
    Game();
    void run();
};