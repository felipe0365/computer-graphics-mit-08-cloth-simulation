#pragma once
#include "Point.h"
#include "Stick.h"
#include <vector>

class Cloth {
private:
  std::vector<Point *> points;
  std::vector<Stick *> sticks;

  int width;
  int height;
  float spacing;
  float gravity;
  int constraintIterations; // iterações para estabilidade

public:
  Cloth(int w, int h, float spacing, float startX, float startY);
  ~Cloth();

  void update(float dt);
  void draw(sf::RenderWindow &window);

  // interações com o mouse
  Point *getPointNear(sf::Vector2f mousePos, float radius = 20.0f);
  void tearAt(Point *point, float radius = 30.0f);

  void constrain(sf::FloatRect bounds);
};
