#include "Cloth.h"
#include "Point.h"
#include <SFML/Graphics.hpp>
#include <algorithm>

int main() {

  // cria janela da aplicação
  sf::RenderWindow window(sf::VideoMode({1200, 800}), "Simulador de tecido");

  // limita framerate
  window.setFramerateLimit(60);

  // cria tecido
  Cloth cloth(30, 30, 15.0f, 200.0f, 50.0f);

  // ponteiro para o ponto sendo arrastado pelo mouse
  Point *draggedPoint = nullptr;

  // clock para medir tempo entre frames
  sf::Clock clock;

  while (window.isOpen()) {
    // calcula delta time
    float dt = clock.restart().asSeconds();

    // limitar dt para evitar time spiral of death
    dt = std::min(dt, 0.016f);

    // processa eventos
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }

      // botao do mouse pressionado
      if (const auto *mousePress =
              event->getIf<sf::Event::MouseButtonPressed>()) {
        if (mousePress->button == sf::Mouse::Button::Left) {
          sf::Vector2f mousePos(static_cast<float>(mousePress->position.x),
                                static_cast<float>(mousePress->position.y));
          draggedPoint = cloth.getPointNear(mousePos, 20.0f);
        }
      }

      if (event->is<sf::Event::MouseButtonReleased>()) {
        draggedPoint = nullptr;
      }
    }

    if (draggedPoint && sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
      sf::Vector2i mousePosPos = sf::Mouse::getPosition(window);
      draggedPoint->setPosition(
          sf::Vector2f(static_cast<float>(mousePosPos.x),
                       static_cast<float>(mousePosPos.y)));
    }

    cloth.update(dt);

    cloth.constrain(sf::FloatRect({0.f, 0.f}, {1200.f, 800.f}));

    window.clear(sf::Color(20, 20, 30));

    cloth.draw(window);

    window.display();
  }

  return 0;
}