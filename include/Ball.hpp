#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>

class Ball
{
  sf::CircleShape mCircle;
  sf::Vector2f movementSpeed;

public:
  sf::FloatRect getBounds() const;
  void draw(sf::RenderWindow& window);
  void accelerate();
  void invertXAxis();
  void invertYAxis();
  bool isGoingDownNow();
  float getMovementSpeedX();
  void move(float deltaTime);
  Ball(float radius, sf::Vector2f initialPosition);
  void checkBounce(float windowWidth);
  bool checkOutWindow(float windowHeight);
};