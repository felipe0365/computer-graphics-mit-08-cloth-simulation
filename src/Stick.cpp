#include "Stick.h"
#include "Point.h"
#include <cmath>

// constructor: conecta dois pontos e calcula a distancia incial entre eles.
// essa distancia incial será o comprimento de repouso
Stick::Stick(Point *p1, Point *p2, float stiffness)
    : p1(p1), p2(p2), stiffness(stiffness), broken(false) {

  // calcula distancia entre os dois pontos
  sf::Vector2f diff = p2->getPosition() - p1->getPosition();
  length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
}

// corrige as posições dos pontos para manter a distancia
void Stick::satisfy() {
  // se rompido n faz nd
  if (broken)
    return;

  // 1. obter posições atuais dos dois pontos
  sf::Vector2f pos1 = p1->getPosition();
  sf::Vector2f pos2 = p2->getPosition();

  // 2. calcular vetor diferença e distancia atual
  sf::Vector2f diff = pos2 - pos1;
  float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);

  // 3. evitar divisão por zero. se os pontos estão exatamente no mesmo lugar,
  // pular
  if (dist < 0.001f)
    return;

  // 4. calcular quanto precisamos corrigir
  float difference = (length - dist) / dist;

  // 5. calcular offset (quanto mover cada ponto)
  sf::Vector2f offset = diff * difference * 0.5f * stiffness;

  // 6. aplicar correções as pontos
  if (!p1->isPinned()) {
    p1->setPosition(post1 - offset);
  }

  if (!p2->isPinned()) {
    p2->setPosition(post2 - offset);
  }
}

// verifica se o stick deve romper
void Stick::checkBreak(float threshold) {
  sf::Vector2f diff = p2->getPosition() - p1->getPosition();
  float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);

  if (dist > length * threshold) {
    broken = true;
  }
}

// renderiza o stick com uma linha reta entre os dois pontos
void Stick::draw(sf::RenderWindow &window) {
  if (broken)
    return;

  sf::Vertex line[] = {sf::Vertex(p1->getPosition(), sf::Color(100, 100, 150)),
                       sf::Vertex(p2->getPosition(), sf::Color(100, 100, 150))};

  window.draw(line, 2, sf::Lines);
}