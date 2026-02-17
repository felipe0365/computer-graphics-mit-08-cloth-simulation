#pragma once

#include <SFML/Graphics.hpp>

/*
representa uma massa corpotal no sistema massa-mola

cada ponto possui:
- posiçaõ atual e anterior
- aceleração (acumula forças como gravidade, vento, etc)
- massa (determina como forças afetam o movimento)
- estado de fixação (pontos fixos n se movem, ex: topo do tecido)
*/
class Point {
private:
  // posição atual: onde o ponto está agora
  sf::Vector2f position;

  // posição anterior: onde o ponto estava no frame passado
  sf::Vector2f oldPosition;

  // aceleração: soma de todas as forças divididas pela massa
  //  a cada frame, acumulamos forças (gravidade, vento) aqui
  //  depois aplicamos na integração e resetamos para o proximo frame
  sf::Vector2f acceleration;

  // massa: quanto mais pesado, menos afetado por forças
  float mass;

  // pinned (fixado): se true, este ponto n se mexe
  bool pinned;

public:
  // contructor: criando um ponto numa posição (x, y) com uma massa
  Point(float x, float y, float mass = 1.0f);

  // atualiza a posição do ponto usando integração de verlet
  // dt = delta time (tempo desde o ultimo frame)
  void update(float dt);

  // adiciona uma força ao ponto (ex: gravidade, vento)
  void addForce(sf::Vector2f force);

  // atalho para adicionar gravidade
  void applyGravitity(float gravity);

  // mantem o ponto dentro dos limits da tela
  void constrain(sf::FloatRect bounds);

  // getter
  sf::Vector2f getPosition() const { return position; }

  // setter: atualiza ambas position e oldPosition
  void setPosition(sf::Vector2f pos);

  // fixa o ponto no lugar
  void pin() { pinned = true; }
  bool isPinned() const { return pinned; }

  // desenha o ponto na tela
  void draw(sf::RenderWindow &window, float radius = 3.0f);
};