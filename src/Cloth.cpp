#include "Cloth.h"
#include "Point.h"
#include "Stick.h"
#include <cmath>

/*
constructor: cria uma grade de pontos conectados por sticks
*/
Cloth::Cloth(int w, int h, float spacing, float startX, float startY)
    : width(w), height(h), spacing(spacing), gravity(980.0f),
      constraintIterations(3) {

  // criar grade de pontos em linhas e colunas
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      // criar novo ponto na posição calculada
      Point *p = new Point(startX + x * spacing, startY + y * spacing);

      // fixar pontos no topo
      if (y == 0) {
        p->pin();
      }

      points.push_back(p);
    }
  }

  // conecta pontos para format tecido
  // cada ponto é conectado a até 6 vizinhos
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      int index = y * width + x;

      // conecta ao ponto à direita, se n estiver na borda direita
      if (x < width - 1) {
        sticks.push_back(new Stick(points[index], points[index + 1], 1.0f));
      }

      // conecta ao ponto abaixo, se n estiver na borda inferior
      if (y < height - 1) {
        sticks.push_back(new Stick(points[index], points[index + width], 1.0f));
      }

      // conecta ao ponto diagnoal inferior direito
      if (x < width - 1 && y < height - 1) {
        sticks.push_back(
            new Stick(points[index], points[index + width + 1], 0.5f));
      }

      // conecta ao ponto diagonal inferior esquerdo
      if (x > 0 && y < height - 1) {
        sticks.push_back(
            new Stick(points[index], points[index + width - 1], 0.5f));
      }
    }
  }
}

// atualiza a fisica de todo o tecido
// loop de fisica que roda a cada frame
void Cloth::update(float dt) {

  // aplicar forças
  for (auto point : points) {
    point->applyGravitity(gravity * dt);
  }

  // integrar posições
  // cada ponto calcula sua nova posição usando verlet. isso move os pontos
  // baseado em velocidade e aceleração
  for (auto point : points) {
    point->update(dt);
  }

  // satistafazer constraints
  for (int i = 0; i < constraintIterations; i++) {
    for (auto stick : sticks) {
      stick->satisfy();
    }
  }

  // verificar rompimentos
  for (auto stick : sticks) {
    stick->checkBreak(1.5f);
  }
}

// renderiza todo o tecido na tela
void Cloth::draw(sf::RenderWindow &window) {
  // camada 1: desenhar todos os sticks
  for (auto stick : sticks) {
    stick->draw(window);
  }

  // camada 2: desenhar todos os pontos
  for (auto point : points) {
    point->draw(window, 2.0f);
  }
}

// encontra um ponto proximo ao cursor do mouse. clicar e arrastar pontos
Point *Cloth::getPointNear(sf::Vector2f mousePos, float radius) {
  // percorre todos os pontos do tecido
  for (auto point : points) {
    // calcula distancia entre o ponto e o mouse
    sf::Vector2f diff = point->getPosition() - mousePos;
    float dist = std::sqrt(diff.x * diff.x + diff.y * diff.y);

    // se o ponto está proximo e n esta fixado
    if (dist < radius && !point->isPinned()) {
      // encontramos um ponto valido. retornar imediatamente
      return point;
    }
  }

  return nullptr;
}

// rompe sticks ao redor de um ponto, simular rasgar
// quando clica com força ou arrasta rapido, pode rasgar o tecido rompendo
// sticks proximos
void Cloth::tearAt(Point *centerPoint, float radius) {
  if (!centerPoint)
    return;

  // obter posição do centro do rasgão
  sf::Vector2f center = centerPoint->getPosition();

  // percorre todos os sticks
  for (auto stick : sticks) {
    // rompe sticks proximos ao ponto
    sf::Vector2f p1 = stick->getPosition1();
    sf::Vector2f p2 = stick->getPosition2();

    // calcular distancias
    sf::Vector2f diff1 = p1 - center;
    float dist1 = std::sqrt(diff1.x * diff1.x + diff1.y * diff1.y);

    sf::Vector2f diff2 = p2 - center;
    float dist2 = std::sqrt(diff2.x * diff2.x + diff2.y * diff2.y);

    if (dist1 < radius || dist2 < radius) {
      stick->breakLink();
    }
  }
}

// mantem todos os pontos dentro de um retangulo
void Cloth::constrain(sf::FloatRect bounds) {
  // aplicar constraint a cada ponto individualmente
  for (auto point : points) {
    point->constrain(bounds);
  }
}

// destructor: limpa memoria alocada
Cloth::~Cloth() {
  // deleta todos os pontos
  for (auto p : points)
    delete p;

  // deleta todos os sticks
  for (auto s : sticks)
    delete s;
}
