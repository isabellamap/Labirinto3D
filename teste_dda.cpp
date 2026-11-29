#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <limits>

int main()
{
    // Nosso mapa: 1 representa parede e 0 representa espaço livre
    std::vector<std::string> mapa = {
        "111111",
        "100001",
        "100001",
        "101101",
        "100001",
        "111111"
    };

    // Posição inicial do jogador
    float posX = 1.5;
    float posY = 1.5;

    // Direção do raio: olhando para a direita
    float rayDirX = 1.0;
    float rayDirY = 0.0;

    // Célula do mapa onde o raio começa
    int mapX = static_cast<int>(posX);
    int mapY = static_cast<int>(posY);

    // Distância entre cruzamentos da grade
    float deltaDistX = (rayDirX == 0)
        ? std::numeric_limits<float>::infinity()
        : std::abs(1.0f / rayDirX);

    float deltaDistY = (rayDirY == 0)
        ? std::numeric_limits<float>::infinity()
        : std::abs(1.0f / rayDirY);

    // Sentido em que o raio avança
    int stepX;
    int stepY;

    // Distância até o próximo limite da grade
    float sideDistX;
    float sideDistY;

    // Define o sentido e a distância inicial no eixo X
    if (rayDirX < 0)
    {
        stepX = -1;
        sideDistX = (posX - mapX) * deltaDistX;
    }
    else
    {
        stepX = 1;
        sideDistX = (mapX + 1.0f - posX) * deltaDistX;
    }

    // Define o sentido e a distância inicial no eixo Y
    if (rayDirY < 0)
    {
        stepY = -1;
        sideDistY = (posY - mapY) * deltaDistY;
    }
    else
    {
        stepY = 1;
        sideDistY = (mapY + 1.0f - posY) * deltaDistY;
    }

    bool hit = false;
    int side = 0;

    // Continua enquanto não encontrar uma parede
    while (!hit)
    {
        // Descobre qual limite da grade será atravessado primeiro
        if (sideDistX < sideDistY)
        {
            sideDistX += deltaDistX;
            mapX += stepX;
            side = 0;
        }
        else
        {
            sideDistY += deltaDistY;
            mapY += stepY;
            side = 1;
        }

        // Verifica se o raio saiu dos limites do mapa
        if (mapY < 0 || mapY >= static_cast<int>(mapa.size()) ||
            mapX < 0 || mapX >= static_cast<int>(mapa[mapY].size()))
        {
            break;
        }

        // Verifica se encontrou uma parede
        if (mapa[mapY][mapX] == '1')
        {
            hit = true;
        }
    }

    if (hit)
    {
        std::cout << "Parede encontrada!\n";
        std::cout << "Coordenadas: X = " << mapX
                  << ", Y = " << mapY << '\n';
        std::cout << "Lado atingido: " << side << '\n';
    }
    else
    {
        std::cout << "O raio saiu do mapa sem encontrar parede.\n";
    }

    return 0;
}