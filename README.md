# Simulador de Tecido (Cloth Simulation) 🧶

Este é um simulador de física 2D que recria o comportamento de um tecido usando um sistema de **Partículas e Molas** (Massa-Mola) e **Integração de Verlet**. O projeto foi desenvolvido em C++ utilizando a biblioteca **SFML 3.0**.

## 🚀 Funcionalidades

- **Simulação Realista**: Movimentação baseada em física, com gravidade e restrições de distância.
- **Interação com Mouse**: Clique e arraste qualquer ponto do tecido para interagir com ele.
- **Sistema de Rompimento (Tear)**: O tecido pode se rasgar se for esticado além do limite ou sofrer muita força.
- **Pontos Fixos**: O topo do tecido está "pinado" (preso), simulando um pano pendurado.
- **Estabilidade**: Utiliza múltiplas iterações de restrição por frame para garantir que o tecido não "exploda" e mantenha sua forma.

## 🛠️ Tecnologias Utilizadas

- **Linguagem**: C++17
- **Biblioteca Gráfica**: SFML 3.0
- **Sistema de Build**: CMake

## 📦 Como Compilar e Rodar

### Pré-requisitos
- Compilador C++ compatível com C++17 (GCC, Clang ou MSVC).
- CMake 3.16 ou superior instalado.
- SFML 3.0 instalado no sistema.

### Passo a Passo

1. Clone o repositório ou baixe os arquivos.
2. Crie uma pasta de build e compile:
   ```bash
   mkdir build
   cd build
   cmake ..
   cmake --build .
   ```
3. Execute o binário gerado:
   ```bash
   ./cloth_sim
   ```

## 🎮 Controles

- **Botão Esquerdo do Mouse**: Clique em um ponto branco para arrastá-lo.
- **Interação Automática**: O tecido reage à gravidade e às forças de estiramento.
- **Rompimento**: Arraste os pontos com força para ver o tecido se rasgar!

## 📂 Estrutura do Projeto

- `src/main.cpp`: Ponto de entrada e loop principal da aplicação.
- `src/Point.h / .cpp`: Representa cada partícula (massa) do sistema.
- `src/Stick.h / .cpp`: Representa as conexões (molas) entre os pontos.
- `src/Cloth.h / .cpp`: Gerencia a grade de pontos e sticks, criando a estrutura do tecido.
