#ifndef RAYCASTER_ENGINE_HPP
#define RAYCASTER_ENGINE_HPP

#include "raylib.h"
#include <cmath>
#include <string>
#include <vector>

// Armazena os resultados de cada raio lançado.
struct ResultadoRaio
{
    float distancia;
    int lado;
    bool encontrouParede;
    float posicaoTextura;
};

// Responsável pelos cálculos do Raycasting e algoritmo DDA.
class RaycasterEngine
{
private:
    int origemX;
    int origemY;
    int tamanhoCelula;

    // Referência ao mapa carregado pelo SceneParser.
    const std::vector<std::string>& mapa;

public:
    RaycasterEngine(
        int x,
        int y,
        int tamanho,
        const std::vector<std::string>& mapaCena)
        : mapa(mapaCena)
    {
        origemX = x;
        origemY = y;
        tamanhoCelula = tamanho;
    }

    // Calcula onde um raio encontra uma parede usando DDA.
    ResultadoRaio calcularRaio(
        Vector2 jogador,
        Vector2 direcaoRaio) const
    {
        if (direcaoRaio.x == 0.0f && direcaoRaio.y == 0.0f)
            return {0.0f, 0, false, 0.0f};

        float posX = (jogador.x - origemX) / tamanhoCelula;
        float posY = (jogador.y - origemY) / tamanhoCelula;

        int mapX = static_cast<int>(posX);
        int mapY = static_cast<int>(posY);

        bool hit = false;
        int lado = 0;

        float deltaDistX = (direcaoRaio.x == 0)
                               ? 1e30f
                               : fabs(1.0f / direcaoRaio.x);

        float deltaDistY = (direcaoRaio.y == 0)
                               ? 1e30f
                               : fabs(1.0f / direcaoRaio.y);

        int stepX = (direcaoRaio.x < 0) ? -1 : 1;
        int stepY = (direcaoRaio.y < 0) ? -1 : 1;

        float sideDistX;
        float sideDistY;

        if (direcaoRaio.x < 0)
            sideDistX = (posX - mapX) * deltaDistX;
        else
            sideDistX = (mapX + 1.0f - posX) * deltaDistX;

        if (direcaoRaio.y < 0)
            sideDistY = (posY - mapY) * deltaDistY;
        else
            sideDistY = (mapY + 1.0f - posY) * deltaDistY;

        if (mapY < 0 || mapY >= static_cast<int>(mapa.size()))
            return {0.0f, 0, false, 0.0f};

        if (mapX < 0 ||
            mapX >= static_cast<int>(mapa[mapY].size()))
            return {0.0f, 0, false, 0.0f};

        if (mapa[mapY][mapX] != '0')
            return {0.0f, 0, false, 0.0f};

        // Percorre o mapa até encontrar uma parede.
        while (!hit)
        {
            if (sideDistX < sideDistY)
            {
                sideDistX += deltaDistX;
                mapX += stepX;
                lado = 0;
            }
            else
            {
                sideDistY += deltaDistY;
                mapY += stepY;
                lado = 1;
            }

            if (mapY < 0 || mapY >= static_cast<int>(mapa.size()))
                return {0.0f, lado, false, 0.0f};

            if (mapX < 0 ||
                mapX >= static_cast<int>(mapa[mapY].size()))
                return {0.0f, lado, false, 0.0f};

            if (mapa[mapY][mapX] != '0')
                hit = true;
        }

        float distancia;

        if (lado == 0)
            distancia = sideDistX - deltaDistX;
        else
            distancia = sideDistY - deltaDistY;

        float pontoImpacto;

        if (lado == 0)
            pontoImpacto = posY + distancia * direcaoRaio.y;
        else
            pontoImpacto = posX + distancia * direcaoRaio.x;

        pontoImpacto -= floor(pontoImpacto);

        return {distancia, lado, hit, pontoImpacto};
    }
};

#endif

