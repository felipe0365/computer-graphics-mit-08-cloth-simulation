#include "Point.h"

/*
Inicializa o ponto numa posição especifica
position e oldPosition começam iguais = velocidade inicial zero
*/
Point::Point(float x, float y, float mass)
    : position(x, y), oldPosition(x, y), acceleration(0, 0), mass(mass),
      pinned(false) {}

// usa integração de verlet para calcular nova posição
void Point::update(float dt) {
  // se o ponto esta pinned, n faz nada
  if (pinned)
    return;

  // 1. calcular velocidade implicita (o quanto o ponto se moveu desde o ultimo
  // frame)
  sf::Vector2f velocity = position - oldPosition;

  // 2. aplicar damping(amortecimento). sem damping, o tecido balançaria
  // eternamente (sem atrito com o ar)
  velocity *= 0.99f; // mantem 99% da velocidade

  // 3. guardar posição atual como "anterior" para o proxima frame
  oldPosition = position;

  // 4. integração de verlet
  // nova_pos = pos_atual + velocidade + aceleração*dt²
  position = position + velocity + acceleration * dt * dt;

  // 5. resetar aceleração para o proximo frame. forças precisam ser aplicadas a
  // cada frame (gravidade n acumula)
  acceleration = sf::Vector2f(0, 0);
}

// adiciona uma força ao ponto
void Point::addForce(sf::Vector2f force) {
  // converter força em aceleração
  acceleration += force / mass;
}

// aplica força gravitacional para baixo
void Point::applyGravitity(float gravity) {
  if (!pinned) {
    // adiciona aceleração no eixo y (para baixo)
    acceleration.y += gravity;
  }
}

// mantem o ponto dentro da tela
void Point::constrain(sf::FloatRect bounds) {
  if (pinned)
    return;

  // verifica cada borda e empurra o ponto de volta se sair

  // superior
  if (position.y < bounds.position.y) {
    position.y = bounds.position.y;
  }

  // inferior
  if (position.y > bounds.position.y + bounds.size.y) {
    position.y = bounds.position.y + bounds.size.y;
  }

  // esquerda
  if (position.x < bounds.position.x) {
    position.x = bounds.position.x;
  }

  // direita
  if (position.x > bounds.position.x + bounds.size.x) {
    position.x = bounds.position.x + bounds.size.x;
  }
}

// define nova posição (usado para arrastar com o mouse)
void Point::setPosition(sf::Vector2f pos) {
  position = pos;
  oldPosition = pos;
}

// renderiza o ponto na tela (pontos pinned aparecerem vermelhos; livres,
// brancos)
void Point::draw(sf::RenderWindow &window, float radius) {
  // cria circulo pequeno
  sf::CircleShape circle(radius);

  circle.setFillColor(pinned ? sf::Color::Red : sf::Color::White);

  circle.setPosition({position.x - radius, position.y - radius});

  window.draw(circle);
}
