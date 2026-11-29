#ifndef SPRITE_RENDERER_HPP
#define SPRITE_RENDERER_HPP

#include "raylib.h"
#include <vector>
#include <cmath>

enum OrientacaoParede
{
    SEM_ORIENTACAO = 0,
    PAREDE_NORTE,
    PAREDE_SUL,
    PAREDE_LESTE,
    PAREDE_OESTE
};

struct Decoracao
{
    Vector2 posicao;
    int tipo;
    OrientacaoParede orientacao = SEM_ORIENTACAO;
};

class SpriteRenderer
{
private:
    int larguraTela;
    int alturaTela;
    float tamanhoCelula;

    void desenharTocha(int x, int baseY, float escala) const
    {
        int chamaY = static_cast<int>(baseY - escala * 0.57f);

        Color ferro = {65, 61, 57, 255};
        Color ferroClaro = {105, 99, 88, 255};
        Color madeira = {75, 43, 25, 255};

        DrawCircle(x, chamaY, escala * 0.34f, {255, 100, 20, 18});
        DrawCircle(x, chamaY, escala * 0.24f, {255, 120, 25, 35});
        DrawCircle(x, chamaY, escala * 0.15f, {255, 150, 35, 65});

        DrawRectangle(
            static_cast<int>(x - escala * 0.13f),
            static_cast<int>(baseY - escala * 0.51f),
            static_cast<int>(escala * 0.26f),
            static_cast<int>(escala * 0.09f),
            ferro);

        DrawCircle(
            static_cast<int>(x - escala * 0.09f),
            static_cast<int>(baseY - escala * 0.465f),
            escala * 0.025f, ferroClaro);

        DrawCircle(
            static_cast<int>(x + escala * 0.09f),
            static_cast<int>(baseY - escala * 0.465f),
            escala * 0.025f, ferroClaro);

        DrawRectangle(
            static_cast<int>(x - escala * 0.035f),
            static_cast<int>(baseY - escala * 0.48f),
            static_cast<int>(escala * 0.07f),
            static_cast<int>(escala * 0.16f),
            ferro);

        DrawLineEx(
            {static_cast<float>(x), baseY - escala * 0.36f},
            {x + escala * 0.10f, baseY - escala * 0.30f},
            escala * 0.035f, ferroClaro);

        DrawRectangle(
            static_cast<int>(x - escala * 0.045f),
            static_cast<int>(baseY - escala * 0.40f),
            static_cast<int>(escala * 0.09f),
            static_cast<int>(escala * 0.25f),
            madeira);

        DrawRectangle(
            static_cast<int>(x - escala * 0.075f),
            static_cast<int>(baseY - escala * 0.43f),
            static_cast<int>(escala * 0.15f),
            static_cast<int>(escala * 0.045f),
            ferroClaro);

        DrawCircle(x, chamaY, escala * 0.12f, ORANGE);

        DrawCircle(
            x,
            static_cast<int>(chamaY - escala * 0.02f),
            escala * 0.065f,
            YELLOW);
    }

    void desenharTochaOrientada(
        int x, int baseY, float escala,
        OrientacaoParede orientacao, Vector2 direcao) const
    {
        float angulo = 0.0f;

        switch (orientacao)
        {
        case PAREDE_NORTE:
        case PAREDE_SUL:
            angulo = atan2(direcao.y, direcao.x) * RAD2DEG;
            break;

        case PAREDE_LESTE:
        case PAREDE_OESTE:
            angulo = atan2(-direcao.x, direcao.y) * RAD2DEG;
            break;

        default:
            desenharTocha(x, baseY, escala);
            return;
        }

        Camera2D camera = {0};
        camera.offset = {(float)x, (float)baseY};
        camera.target = {(float)x, (float)baseY};
        camera.rotation = angulo;
        camera.zoom = 1.0f;

        BeginMode2D(camera);
        desenharTocha(x, baseY, escala);
        EndMode2D();
    }

    void desenharCristal(int x, int baseY, float escala) const
    {
        Color pedra = {85, 78, 70, 255};
        Color pedraClara = {125, 115, 101, 255};
        Color sombra = {45, 42, 39, 255};

        float s = escala;

        DrawRectangle(
            static_cast<int>(x - s * 0.23f),
            static_cast<int>(baseY - s * 0.16f),
            static_cast<int>(s * 0.46f),
            static_cast<int>(s * 0.16f),
            sombra);

        DrawRectangle(
            static_cast<int>(x - s * 0.17f),
            static_cast<int>(baseY - s * 0.43f),
            static_cast<int>(s * 0.34f),
            static_cast<int>(s * 0.28f),
            pedra);

        DrawRectangle(
            static_cast<int>(x - s * 0.21f),
            static_cast<int>(baseY - s * 0.46f),
            static_cast<int>(s * 0.42f),
            static_cast<int>(s * 0.06f),
            pedraClara);

        Vector2 topo = {(float)x, baseY - s * 0.88f};
        Vector2 esquerda = {x - s * 0.13f, baseY - s * 0.46f};
        Vector2 direita = {x + s * 0.13f, baseY - s * 0.46f};
        Vector2 centro = {(float)x, baseY - s * 0.20f};

        DrawCircle(x, static_cast<int>(baseY - s * 0.63f),
                   s * 0.19f, {35, 100, 180, 45});

        DrawTriangle(topo, esquerda, direita, SKYBLUE);
        DrawTriangle(centro, direita, esquerda, BLUE);
        DrawLineEx(topo, centro, 2.0f, WHITE);
    }

    void desenharArmadura(int x, int baseY, float escala) const
    {
        float s = escala * 0.80f;

        // Pedestal compacto.
        DrawRectangle(
            static_cast<int>(x - s * 0.30f),
            static_cast<int>(baseY - s * 0.14f),
            static_cast<int>(s * 0.60f),
            static_cast<int>(s * 0.14f),
            DARKGRAY);

        DrawRectangle(
            static_cast<int>(x - s * 0.23f),
            static_cast<int>(baseY - s * 0.43f),
            static_cast<int>(s * 0.46f),
            static_cast<int>(s * 0.29f),
            {85, 78, 70, 255});

        DrawRectangle(
            static_cast<int>(x - s * 0.27f),
            static_cast<int>(baseY - s * 0.47f),
            static_cast<int>(s * 0.54f),
            static_cast<int>(s * 0.06f),
            {135, 124, 108, 255});

        // Capacete.
        DrawCircle(x, static_cast<int>(baseY - s * 0.72f),
                   s * 0.11f, LIGHTGRAY);

        DrawRectangle(
            static_cast<int>(x - s * 0.10f),
            static_cast<int>(baseY - s * 0.82f),
            static_cast<int>(s * 0.20f),
            static_cast<int>(s * 0.08f),
            DARKGRAY);

        // Peitoral.
        DrawRectangle(
            static_cast<int>(x - s * 0.19f),
            static_cast<int>(baseY - s * 0.58f),
            static_cast<int>(s * 0.38f),
            static_cast<int>(s * 0.30f),
            GRAY);

        // Ombreiras.
        DrawCircle(
            static_cast<int>(x - s * 0.20f),
            static_cast<int>(baseY - s * 0.52f),
            s * 0.09f, LIGHTGRAY);

        DrawCircle(
            static_cast<int>(x + s * 0.20f),
            static_cast<int>(baseY - s * 0.52f),
            s * 0.09f, LIGHTGRAY);

        // Braços.
        DrawRectangle(
            static_cast<int>(x - s * 0.29f),
            static_cast<int>(baseY - s * 0.48f),
            static_cast<int>(s * 0.09f),
            static_cast<int>(s * 0.30f),
            DARKGRAY);

        DrawRectangle(
            static_cast<int>(x + s * 0.20f),
            static_cast<int>(baseY - s * 0.48f),
            static_cast<int>(s * 0.09f),
            static_cast<int>(s * 0.30f),
            DARKGRAY);

        // Pernas.
        DrawRectangle(
            static_cast<int>(x - s * 0.15f),
            static_cast<int>(baseY - s * 0.24f),
            static_cast<int>(s * 0.12f),
            static_cast<int>(s * 0.24f),
            DARKGRAY);

        DrawRectangle(
            static_cast<int>(x + s * 0.03f),
            static_cast<int>(baseY - s * 0.24f),
            static_cast<int>(s * 0.12f),
            static_cast<int>(s * 0.24f),
            DARKGRAY);
    }

    void desenharChave(int x, int baseY, float escala) const
    {
        DrawCircleLines(x, static_cast<int>(baseY - escala * 0.55f),
                        escala * 0.13f, GOLD);

        DrawCircle(x, static_cast<int>(baseY - escala * 0.55f),
                   escala * 0.07f, GOLD);

        DrawRectangle(
            static_cast<int>(x - escala * 0.025f),
            static_cast<int>(baseY - escala * 0.42f),
            static_cast<int>(escala * 0.05f),
            static_cast<int>(escala * 0.30f),
            GOLD);

        DrawRectangle(
            static_cast<int>(x),
            static_cast<int>(baseY - escala * 0.18f),
            static_cast<int>(escala * 0.12f),
            static_cast<int>(escala * 0.05f),
            GOLD);

        DrawRectangle(
            static_cast<int>(x),
            static_cast<int>(baseY - escala * 0.27f),
            static_cast<int>(escala * 0.10f),
            static_cast<int>(escala * 0.05f),
            GOLD);
    }

    void desenharPortao(int x, int baseY, float escala) const
    {
        float largura = escala * 0.48f;
        float altura = escala * 0.85f;

        int esquerda = static_cast<int>(x - largura / 2.0f);
        int topo = static_cast<int>(baseY - altura);

        DrawRectangle(
            esquerda - static_cast<int>(escala * 0.07f),
            topo - static_cast<int>(escala * 0.08f),
            static_cast<int>(largura + escala * 0.14f),
            static_cast<int>(altura + escala * 0.08f),
            DARKGRAY);

        DrawRectangle(esquerda, topo,
                      static_cast<int>(largura),
                      static_cast<int>(altura), BLACK);

        for (int i = 0; i < 5; i++)
        {
            int barraX = esquerda +
                         static_cast<int>(largura * i / 4.0f);

            DrawRectangle(barraX, topo,
                          static_cast<int>(escala * 0.035f),
                          static_cast<int>(altura), LIGHTGRAY);
        }

        DrawRectangle(esquerda,
                      static_cast<int>(topo + altura * 0.30f),
                      static_cast<int>(largura),
                      static_cast<int>(escala * 0.045f), GRAY);

        DrawRectangle(esquerda,
                      static_cast<int>(topo + altura * 0.70f),
                      static_cast<int>(largura),
                      static_cast<int>(escala * 0.045f), GRAY);

        DrawRectangle(
            esquerda - static_cast<int>(escala * 0.07f),
            topo,
            static_cast<int>(escala * 0.07f),
            static_cast<int>(altura), GOLD);

        DrawRectangle(
            esquerda + static_cast<int>(largura),
            topo,
            static_cast<int>(escala * 0.07f),
            static_cast<int>(altura), GOLD);

        DrawRectangle(
            esquerda - static_cast<int>(escala * 0.07f),
            topo - static_cast<int>(escala * 0.08f),
            static_cast<int>(largura + escala * 0.14f),
            static_cast<int>(escala * 0.08f), GOLD);
    }

    void desenharArco(int x, int baseY, float escala) const
    {
        float largura = escala * 0.95f;
        float altura = escala * 1.15f;

        float topo = baseY - altura;
        float inicioCurva = topo + altura * 0.38f;

        int esquerda = static_cast<int>(x - largura / 2.0f);
        int direita = static_cast<int>(x + largura / 2.0f);

        float espessura = escala * 0.10f;

        Color pedra = {105, 99, 91, 255};
        Color pedraClara = {145, 136, 122, 255};
        Color pedraEscura = {72, 67, 61, 255};
        Color sombra = {48, 45, 42, 255};

        DrawRectangle(
            esquerda,
            static_cast<int>(inicioCurva),
            static_cast<int>(espessura),
            static_cast<int>(baseY - inicioCurva),
            pedra);

        DrawRectangle(
            direita - static_cast<int>(espessura),
            static_cast<int>(inicioCurva),
            static_cast<int>(espessura),
            static_cast<int>(baseY - inicioCurva),
            pedra);

        DrawRectangle(
            esquerda + static_cast<int>(espessura * 0.70f),
            static_cast<int>(inicioCurva),
            static_cast<int>(escala * 0.025f),
            static_cast<int>(baseY - inicioCurva),
            sombra);

        DrawRectangle(
            direita - static_cast<int>(espessura * 0.70f),
            static_cast<int>(inicioCurva),
            static_cast<int>(escala * 0.025f),
            static_cast<int>(baseY - inicioCurva),
            sombra);

        DrawRectangle(
            esquerda - static_cast<int>(escala * 0.035f),
            static_cast<int>(baseY - escala * 0.12f),
            static_cast<int>(espessura + escala * 0.07f),
            static_cast<int>(escala * 0.12f),
            pedraClara);

        DrawRectangle(
            direita - static_cast<int>(espessura) -
                static_cast<int>(escala * 0.035f),
            static_cast<int>(baseY - escala * 0.12f),
            static_cast<int>(espessura + escala * 0.07f),
            static_cast<int>(escala * 0.12f),
            pedraClara);

        Vector2 pontoEsquerdo = {
            static_cast<float>(esquerda), inicioCurva};

        Vector2 ponta = {
            static_cast<float>(x), topo};

        Vector2 pontoDireito = {
            static_cast<float>(direita), inicioCurva};

        DrawLineEx(pontoEsquerdo, ponta,
                   espessura * 1.45f, pedraEscura);

        DrawLineEx(ponta, pontoDireito,
                   espessura * 1.45f, pedraEscura);

        DrawLineEx(
            {static_cast<float>(esquerda + espessura),
             inicioCurva + escala * 0.03f},
            {static_cast<float>(x), topo + escala * 0.12f},
            escala * 0.045f, pedraClara);

        DrawLineEx(
            {static_cast<float>(x), topo + escala * 0.12f},
            {static_cast<float>(direita - espessura),
             inicioCurva + escala * 0.03f},
            escala * 0.045f, pedraClara);

        for (int i = 1; i <= 3; i++)
        {
            float proporcao = i / 4.0f;

            int y = static_cast<int>(
                inicioCurva + (baseY - inicioCurva) * proporcao);

            DrawLineEx(
                {static_cast<float>(esquerda), static_cast<float>(y)},
                {static_cast<float>(esquerda) + espessura,
                 static_cast<float>(y)},
                escala * 0.018f, pedraEscura);

            DrawLineEx(
                {static_cast<float>(direita) - espessura,
                 static_cast<float>(y)},
                {static_cast<float>(direita), static_cast<float>(y)},
                escala * 0.018f, pedraEscura);
        }

        // Cristal magico no topo do arco.
        int cristalY = static_cast<int>(topo + escala * 0.22f);

        DrawCircle(x, cristalY, escala * 0.10f,
                   {35, 100, 180, 75});

        Vector2 cristalTopo = {
            static_cast<float>(x),
            static_cast<float>(cristalY - escala * 0.07f)};

        Vector2 cristalEsquerda = {
            x - escala * 0.045f, static_cast<float>(cristalY)};

        Vector2 cristalDireita = {
            x + escala * 0.045f, static_cast<float>(cristalY)};

        Vector2 cristalBase = {
            static_cast<float>(x),
            static_cast<float>(cristalY + escala * 0.07f)};

        DrawTriangle(cristalTopo, cristalEsquerda,
                     cristalDireita, SKYBLUE);

        DrawTriangle(cristalBase, cristalDireita,
                     cristalEsquerda, BLUE);

        DrawLineEx(cristalTopo, cristalBase,
                   escala * 0.012f, WHITE);

        DrawRectangle(
            esquerda - static_cast<int>(escala * 0.025f),
            static_cast<int>(inicioCurva),
            static_cast<int>(espessura + escala * 0.05f),
            static_cast<int>(escala * 0.07f),
            pedraClara);

        DrawRectangle(
            direita - static_cast<int>(espessura) -
                static_cast<int>(escala * 0.025f),
            static_cast<int>(inicioCurva),
            static_cast<int>(espessura + escala * 0.05f),
            static_cast<int>(escala * 0.07f),
            pedraClara);

        DrawCircle(x, static_cast<int>(topo + escala * 0.12f),
                   escala * 0.055f, pedraClara);

        DrawCircle(x, static_cast<int>(topo + escala * 0.12f),
                   escala * 0.025f, pedraEscura);
    }

public:
    SpriteRenderer(int largura, int altura, int tamanho)
    {
        larguraTela = largura;
        alturaTela = altura;
        tamanhoCelula = static_cast<float>(tamanho);
    }

    void desenhar(
        Vector2 jogador,
        Vector2 direcao,
        const std::vector<Decoracao> &decoracoes,
        const std::vector<float> &zBuffer) const
    {
        const float CAMPO_VISAO = 66.0f * DEG2RAD;
        float comprimentoPlano = tan(CAMPO_VISAO / 2.0f);

        Vector2 planoCamera = {
            -direcao.y * comprimentoPlano,
            direcao.x * comprimentoPlano};

        float determinante =
            planoCamera.x * direcao.y -
            direcao.x * planoCamera.y;

        if (fabs(determinante) < 0.0001f)
            return;

        float inversoDeterminante = 1.0f / determinante;

        for (const Decoracao &decoracao : decoracoes)
        {
            float spriteX =
                (decoracao.posicao.x - jogador.x) / tamanhoCelula;

            float spriteY =
                (decoracao.posicao.y - jogador.y) / tamanhoCelula;

            float transformX = inversoDeterminante *
                               (direcao.y * spriteX - direcao.x * spriteY);

            float transformY = inversoDeterminante *
                               (-planoCamera.y * spriteX +
                                planoCamera.x * spriteY);

            if (transformY <= 0.1f)
                continue;

            int telaX = static_cast<int>(
                larguraTela / 2.0f *
                (1.0f + transformX / transformY));

            float escala = alturaTela / transformY;

            if (escala < 2.0f)
                continue;

            float escalaObjeto;
            int baseY;

            switch (decoracao.tipo)
            {
            case 0:
                escalaObjeto = escala * 0.75f;
                baseY = static_cast<int>(
                    alturaTela / 2.0f + escala * 0.42f);
                break;

            case 1:
                escalaObjeto = escala * 1.0f;
                baseY = static_cast<int>(
                    alturaTela / 2.0f + escala * 0.50f);
                break;

            case 2:
                escalaObjeto = escala * 0.90f;
                baseY = static_cast<int>(
                    alturaTela / 2.0f + escala * 0.50f);
                break;

            case 3:
                escalaObjeto = escala * 0.65f;
                baseY = static_cast<int>(
                    alturaTela / 2.0f + escala * 0.50f);
                break;

            case 4:
                escalaObjeto = escala * 1.35f;
                baseY = static_cast<int>(
                    alturaTela / 2.0f + escala * 0.50f);
                break;

            case 5:
                escalaObjeto = escala * 1.0f;
                baseY = static_cast<int>(
                    alturaTela / 2.0f + escala * 0.50f);
                break;

            default:
                continue;
            }

            float larguraSprite =
                escalaObjeto * (decoracao.tipo == 5 ? 1.05f : 0.60f);

            int inicioX = static_cast<int>(
                telaX - larguraSprite / 2.0f);

            int fimX = static_cast<int>(
                telaX + larguraSprite / 2.0f);

            if (fimX < 0 || inicioX >= larguraTela)
                continue;

            int centroX = telaX;

            if (centroX < 0 ||
                centroX >= static_cast<int>(zBuffer.size()))
                continue;

            if (transformY >= zBuffer[centroX])
                continue;

            switch (decoracao.tipo)
            {
            case 0:
                desenharTochaOrientada(
                    telaX, baseY, escalaObjeto,
                    decoracao.orientacao, direcao);
                break;

            case 1:
                desenharCristal(telaX, baseY, escalaObjeto);
                break;

            case 2:
                desenharArmadura(telaX, baseY, escalaObjeto);
                break;

            case 3:
                desenharChave(telaX, baseY, escalaObjeto);
                break;

            case 4:
                desenharPortao(telaX, baseY, escalaObjeto);
                break;

            case 5:
                desenharArco(telaX, baseY, escalaObjeto);
                break;
            }
        }
    }
};

#endif
