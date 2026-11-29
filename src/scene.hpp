#ifndef SCENE_HPP
#define SCENE_HPP

#include <string>
#include <vector>

// Representa uma cor RGB.
struct CorRGB
{
    int r;
    int g;
    int b;
};

// Representa a posição e direção inicial do jogador.
struct JogadorInicial
{
    int x;
    int y;
    char direcao;
};

// Guarda todas as informações da cena.
struct Scene
{
    std::vector<std::string> mapa;

    std::string texturaNO;
    std::string texturaSO;
    std::string texturaWE;
    std::string texturaEA;

    CorRGB corChao;
    CorRGB corTeto;

    JogadorInicial jogador;
};

#endif
