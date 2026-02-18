#pragma once

#include "Point.h"

/*
Representa uma "Mola" ou "Constraint" entre dois pontos

um stick conecta dois pontos e tenta mante-los a uma distancia fixa. Isso cria o
tecido - uma rede de pontos interconectados

tipos de conexão num tecido:
- horizontais: conecta ponto a direita
- verticais: conecta ponto abaixo
- diagonais: adiciona rigidez (evita dobrar facilmente)
*/
class Stick {
private:
  // ponteiros para os dois pontos conectados
  Point *p1;
  Point *p2;

  // distancia de repouso entre os pontos. o stick sempre tentará manter os
  // pontos a esta distancia
  float length;

  // rigidez da mola
  //  1.0 = completamente rigido
  //  0.5 = mais flexivel
  float stiffness;

  // usado para simular "rasgar" o tecido
  bool broken;

public:
  // constructor: conecta dois pontos com uma rigidez
  Stick(Point *p1, Point *p2, float stiffness = 1.0f);

  // aplica constraint (puxa/empurra os pontos)
  // este metodo mantem a distancia entre os pontos
  // chamado multiplas vezes por frame para estabilidade
  void satisfy();

  // verifica se o Stick deve romper
  // se esticado muito além do comprimento original, rompe
  void checkBreak(float threshold = 2.0f);

  bool isBroken() const { return broken; }

  // Retorna a posição dos pontos conectados
  sf::Vector2f getPosition1() const { return p1->getPosition(); }
  sf::Vector2f getPosition2() const { return p2->getPosition(); }

  // Rompe o stick manualmente
  void breakLink() { broken = true; }

  // desenha uma linha entre dois pontos
  void draw(sf::RenderWindow &window);
};
