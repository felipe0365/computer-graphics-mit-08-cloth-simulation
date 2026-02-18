cmake_minimum_required(VERSION 3.16)
project(ClothSimulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML 3.0 usa componentes com letra maiúscula
find_package(SFML 3.0 COMPONENTS Graphics Window System REQUIRED)

add_executable(cloth_sim
    src/main.cpp
    src/Point.cpp
    src/Stick.cpp
    src/Cloth.cpp
)

# Na versão 3.0, os nomes também mudaram no target_link
target_link_libraries(cloth_sim 
    SFML::Graphics 
    SFML::Window 
    SFML::System
)

target_include_directories(cloth_sim PRIVATE src)
