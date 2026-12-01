#ifndef PLAYER_HPP
#define PLAYER_HPP

#include "raylib.h"
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>

class Player
{
private:
    Vector2 posicao;
    Vector2 direcao;

    float angulo;
    float raioColisao;

    int origemX;
    int origemY;
    int tamanhoCelula;

    const std::vector<std::string>& mapa;

    bool ehParede(float x, float y) const
    {
        float pontosX[4] = {
            x - raioColisao, x + raioColisao,
            x - raioColisao, x + raioColisao
        };

        float pontosY[4] = {
            y - raioColisao, y - raioColisao,
            y + raioColisao, y + raioColisao
        };

        for (int i = 0; i < 4; i++)
        {
            int coluna = static_cast<int>(
                floor((pontosX[i] - origemX) / tamanhoCelula));

            int linha = static_cast<int>(
                floor((pontosY[i] - origemY) / tamanhoCelula));

            if (linha < 0 || linha >= static_cast<int>(mapa.size()))
                return true;

            if (coluna < 0 ||
                coluna >= static_cast<int>(mapa[linha].size()))
                return true;

            if (mapa[linha][coluna] != '0')
                return true;
        }

        return false;
    }

public:
    Player(
        int x,
        int y,
        int tamanho,
        const std::vector<std::string>& mapaCena,
        int jogadorX,
        int jogadorY,
        char direcaoInicial)
        : mapa(mapaCena)
    {
        origemX = x;
        origemY = y;
        tamanhoCelula = tamanho;

        posicao = {
            origemX + (jogadorX + 0.5f) * tamanhoCelula,
            origemY + (jogadorY + 0.5f) * tamanhoCelula
        };

        switch (direcaoInicial)
        {
        case 'N':
            angulo = -PI / 2.0f;
            break;

        case 'S':
            angulo = PI / 2.0f;
            break;

        case 'W':
            angulo = PI;
            break;

        case 'E':
        default:
            angulo = 0.0f;
            break;
        }

        direcao = {
            static_cast<float>(cos(angulo)),
            static_cast<float>(sin(angulo))
        };

        raioColisao = 8.0f;
    }

    void atualizar(
        float tempo,
        float velocidade,
        float velocidadeRotacao)
    {
        float deslocamento = velocidade * tempo;
        float rotacao = velocidadeRotacao * tempo;

        if (IsKeyDown(KEY_LEFT))
            angulo -= rotacao;

        if (IsKeyDown(KEY_RIGHT))
            angulo += rotacao;

        direcao.x = static_cast<float>(cos(angulo));
        direcao.y = static_cast<float>(sin(angulo));

        Vector2 movimento = {0.0f, 0.0f};

        if (IsKeyDown(KEY_W))
        {
            movimento.x += direcao.x;
            movimento.y += direcao.y;
        }

        if (IsKeyDown(KEY_S))
        {
            movimento.x -= direcao.x;
            movimento.y -= direcao.y;
        }

        if (IsKeyDown(KEY_A))
        {
            movimento.x += direcao.y;
            movimento.y -= direcao.x;
        }

        if (IsKeyDown(KEY_D))
        {
            movimento.x -= direcao.y;
            movimento.y += direcao.x;
        }

        float comprimento = sqrt(
            movimento.x * movimento.x +
            movimento.y * movimento.y
        );

        if (comprimento <= 0.0f)
            return;

        movimento.x /= comprimento;
        movimento.y /= comprimento;

        // Divide o deslocamento em pequenos passos.
        // Isso reduz o risco de atravessar paredes.
        const float tamanhoPasso = 4.0f;

        int quantidadePassos = std::max(
            1,
            static_cast<int>(ceil(deslocamento / tamanhoPasso))
        );

        float passoX = movimento.x * deslocamento / quantidadePassos;
        float passoY = movimento.y * deslocamento / quantidadePassos;

        for (int i = 0; i < quantidadePassos; i++)
        {
            float proximoX = posicao.x + passoX;

            if (!ehParede(proximoX, posicao.y))
                posicao.x = proximoX;

            float proximoY = posicao.y + passoY;

            if (!ehParede(posicao.x, proximoY))
                posicao.y = proximoY;
        }
    }

    Vector2 getPosicao() const
    {
        return posicao;
    }

    Vector2 getDirecao() const
    {
        return direcao;
    }
};

#endif