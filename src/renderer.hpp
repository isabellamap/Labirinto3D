#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "raylib.h"
#include "raycaster_engine.hpp"

#include <cmath>
#include <vector>
#include <algorithm>

// Responsável por desenhar a visão 3D do jogo.
class Renderer
{
private:
    int larguraTela;
    int alturaTela;

    int origemX = 150;
    int origemY = 100;
    int tamanhoCelula = 50;

    std::vector<float> zBuffer;

    // Textura original do piso.
    Image texturaPiso{};

    // Textura original do teto.
    Image texturaTeto{};

    // Buffers utilizados para desenhar as texturas.
    Texture2D pisoRenderizado{};
    Texture2D tetoRenderizado{};

    std::vector<Color> pixelsPiso;
    std::vector<Color> pixelsTeto;

    bool pisoDisponivel = false;
    bool tetoDisponivel = false;

    // Desenha o piso com perspectiva.
    void desenharPiso(
        Vector2 jogador,
        Vector2 direcao,
        Vector2 planoCamera,
        Color corChao)
    {
        if (!pisoDisponivel)
        {
            DrawRectangle(
                0,
                alturaTela / 2,
                larguraTela,
                alturaTela / 2,
                corChao);

            return;
        }

        Color* pixelsOriginais =
            static_cast<Color*>(texturaPiso.data);

        int larguraTextura = texturaPiso.width;
        int alturaTextura = texturaPiso.height;

        float posJogadorX =
            (jogador.x - origemX) / tamanhoCelula;

        float posJogadorY =
            (jogador.y - origemY) / tamanhoCelula;

        Vector2 raioEsquerdo = {
            direcao.x - planoCamera.x,
            direcao.y - planoCamera.y
        };

        Vector2 raioDireito = {
            direcao.x + planoCamera.x,
            direcao.y + planoCamera.y
        };

        for (int y = alturaTela / 2;
             y < alturaTela;
             y++)
        {
            float distanciaLinha =
                (alturaTela / 2.0f) /
                (y - alturaTela / 2.0f + 0.001f);

            float passoX =
                distanciaLinha *
                (raioDireito.x - raioEsquerdo.x) /
                larguraTela;

            float passoY =
                distanciaLinha *
                (raioDireito.y - raioEsquerdo.y) /
                larguraTela;

            float pisoX =
                posJogadorX +
                distanciaLinha * raioEsquerdo.x;

            float pisoY =
                posJogadorY +
                distanciaLinha * raioEsquerdo.y;

            float brilho =
                1.0f / (1.0f + distanciaLinha * 0.12f);

            if (brilho < 0.40f)
                brilho = 0.40f;

            float tomR =
                0.75f + corChao.r / 255.0f * 0.25f;

            float tomG =
                0.75f + corChao.g / 255.0f * 0.25f;

            float tomB =
                0.75f + corChao.b / 255.0f * 0.25f;

            for (int x = 0; x < larguraTela; x++)
            {
                float fracaoX = pisoX - floor(pisoX);
                float fracaoY = pisoY - floor(pisoY);

                int texturaX =
                    static_cast<int>(fracaoX * larguraTextura);

                int texturaY =
                    static_cast<int>(fracaoY * alturaTextura);

                texturaX = std::clamp(
                    texturaX, 0, larguraTextura - 1);

                texturaY = std::clamp(
                    texturaY, 0, alturaTextura - 1);

                Color cor =
                    pixelsOriginais[
                        texturaY * larguraTextura + texturaX];

                Color resultado = {
                    static_cast<unsigned char>(
                        std::min(255.0f, cor.r * brilho * tomR)),

                    static_cast<unsigned char>(
                        std::min(255.0f, cor.g * brilho * tomG)),

                    static_cast<unsigned char>(
                        std::min(255.0f, cor.b * brilho * tomB)),

                    255
                };

                int destinoY = y - alturaTela / 2;

                pixelsPiso[
                    destinoY * larguraTela + x] = resultado;

                pisoX += passoX;
                pisoY += passoY;
            }
        }

        UpdateTexture(
            pisoRenderizado,
            pixelsPiso.data());

        DrawTexture(
            pisoRenderizado,
            0,
            alturaTela / 2,
            WHITE);
    }

    // Desenha o teto com perspectiva.
    void desenharTeto(
        Vector2 jogador,
        Vector2 direcao,
        Vector2 planoCamera,
        Color corTeto)
    {
        if (!tetoDisponivel)
        {
            DrawRectangle(
                0,
                0,
                larguraTela,
                alturaTela / 2,
                corTeto);

            return;
        }

        Color* pixelsOriginais =
            static_cast<Color*>(texturaTeto.data);

        int larguraTextura = texturaTeto.width;
        int alturaTextura = texturaTeto.height;

        float posJogadorX =
            (jogador.x - origemX) / tamanhoCelula;

        float posJogadorY =
            (jogador.y - origemY) / tamanhoCelula;

        Vector2 raioEsquerdo = {
            direcao.x - planoCamera.x,
            direcao.y - planoCamera.y
        };

        Vector2 raioDireito = {
            direcao.x + planoCamera.x,
            direcao.y + planoCamera.y
        };

        for (int y = 0; y < alturaTela / 2; y++)
        {
            float distanciaLinha =
                (alturaTela / 2.0f) /
                (alturaTela / 2.0f - y);

            float passoX =
                distanciaLinha *
                (raioDireito.x - raioEsquerdo.x) /
                larguraTela;

            float passoY =
                distanciaLinha *
                (raioDireito.y - raioEsquerdo.y) /
                larguraTela;

            float tetoX =
                posJogadorX +
                distanciaLinha * raioEsquerdo.x;

            float tetoY =
                posJogadorY +
                distanciaLinha * raioEsquerdo.y;

            float brilho =
                1.0f / (1.0f + distanciaLinha * 0.10f);

            if (brilho < 0.45f)
                brilho = 0.45f;

            for (int x = 0; x < larguraTela; x++)
            {
                float fracaoX = tetoX - floor(tetoX);
                float fracaoY = tetoY - floor(tetoY);

                int texturaX =
                    static_cast<int>(fracaoX * larguraTextura);

                int texturaY =
                    static_cast<int>(fracaoY * alturaTextura);

                texturaX = std::clamp(
                    texturaX, 0, larguraTextura - 1);

                texturaY = std::clamp(
                    texturaY, 0, alturaTextura - 1);

                Color cor =
                    pixelsOriginais[
                        texturaY * larguraTextura + texturaX];

                Color resultado = {
                    static_cast<unsigned char>(cor.r * brilho),
                    static_cast<unsigned char>(cor.g * brilho),
                    static_cast<unsigned char>(cor.b * brilho),
                    255
                };

                pixelsTeto[y * larguraTela + x] = resultado;

                tetoX += passoX;
                tetoY += passoY;
            }
        }

        UpdateTexture(
            tetoRenderizado,
            pixelsTeto.data());

        DrawTexture(
            tetoRenderizado,
            0,
            0,
            WHITE);
    }

public:
    Renderer(int largura, int altura)
    {
        larguraTela = largura;
        alturaTela = altura;

        zBuffer.resize(larguraTela, 1e30f);

        // Carrega a textura do piso.
        texturaPiso = LoadImage(
            "assets/textures/piso_castelo_convertido.png");

        if (texturaPiso.data != nullptr)
        {
            ImageFormat(
                &texturaPiso,
                PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

            pisoRenderizado = LoadTextureFromImage(
                GenImageColor(1, 1, BLANK));

            Image imagemBuffer = GenImageColor(
                larguraTela,
                alturaTela / 2,
                BLANK);

            if (pisoRenderizado.id != 0)
                UnloadTexture(pisoRenderizado);

            pisoRenderizado =
                LoadTextureFromImage(imagemBuffer);

            UnloadImage(imagemBuffer);

            if (pisoRenderizado.id != 0)
            {
                pixelsPiso.resize(
                    larguraTela * (alturaTela / 2));

                pisoDisponivel = true;

                TraceLog(
                    LOG_INFO,
                    "Textura do piso carregada com sucesso!");
            }
        }
        else
        {
            TraceLog(
                LOG_WARNING,
                "Textura do piso nao encontrada.");
        }

        // Carrega a textura do teto.
        texturaTeto = LoadImage(
            "assets/textures/teto_castelo.png");

        if (texturaTeto.data != nullptr)
        {
            ImageFormat(
                &texturaTeto,
                PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);

            Image imagemBuffer = GenImageColor(
                larguraTela,
                alturaTela / 2,
                BLANK);

            tetoRenderizado =
                LoadTextureFromImage(imagemBuffer);

            UnloadImage(imagemBuffer);

            if (tetoRenderizado.id != 0)
            {
                pixelsTeto.resize(
                    larguraTela * (alturaTela / 2));

                tetoDisponivel = true;

                TraceLog(
                    LOG_INFO,
                    "Textura do teto carregada com sucesso!");
            }
        }
        else
        {
            TraceLog(
                LOG_WARNING,
                "Textura do teto nao encontrada. Usando cor do cenario.");
        }
    }

    const std::vector<float>& getZBuffer() const
    {
        return zBuffer;
    }

    void desenhar(
        Vector2 jogador,
        Vector2 direcao,
        const RaycasterEngine& raycaster,
        Texture2D texturaNO,
        Texture2D texturaSO,
        Texture2D texturaWE,
        Texture2D texturaEA,
        Color corTeto,
        Color corChao)
    {
        const float CAMPO_VISAO = 66.0f * DEG2RAD;

        float comprimentoPlano =
            tan(CAMPO_VISAO / 2.0f);

        Vector2 planoCamera = {
            -direcao.y * comprimentoPlano,
            direcao.x * comprimentoPlano
        };

        // Desenha o teto texturizado.
        desenharTeto(
            jogador,
            direcao,
            planoCamera,
            corTeto);

        // Desenha o piso texturizado.
        desenharPiso(
            jogador,
            direcao,
            planoCamera,
            corChao);

        // Desenha as paredes.
        for (int x = 0; x < larguraTela; x++)
        {
            float cameraX =
                2.0f * x / larguraTela - 1.0f;

            Vector2 direcaoRaio = {
                direcao.x + planoCamera.x * cameraX,
                direcao.y + planoCamera.y * cameraX
            };

            ResultadoRaio resultado =
                raycaster.calcularRaio(
                    jogador,
                    direcaoRaio);

            zBuffer[x] = resultado.encontrouParede
                             ? resultado.distancia
                             : 1e30f;

            if (resultado.encontrouParede &&
                resultado.distancia > 0.0f)
            {
                Texture2D texturaParede;

                if (resultado.lado == 0)
                {
                    texturaParede =
                        direcaoRaio.x > 0
                            ? texturaWE
                            : texturaEA;
                }
                else
                {
                    texturaParede =
                        direcaoRaio.y > 0
                            ? texturaNO
                            : texturaSO;
                }

                if (texturaParede.id == 0)
                    continue;

                int alturaParede =
                    static_cast<int>(
                        alturaTela / resultado.distancia);

                int inicioParede =
                    alturaTela / 2 - alturaParede / 2;

                int fimParede =
                    alturaTela / 2 + alturaParede / 2;

                if (inicioParede < 0)
                    inicioParede = 0;

                if (fimParede >= alturaTela)
                    fimParede = alturaTela - 1;

                int texturaX =
                    static_cast<int>(
                        resultado.posicaoTextura *
                        texturaParede.width);

                texturaX = std::clamp(
                    texturaX,
                    0,
                    texturaParede.width - 1);

                if ((resultado.lado == 0 &&
                     direcaoRaio.x > 0) ||
                    (resultado.lado == 1 &&
                     direcaoRaio.y < 0))
                {
                    texturaX =
                        texturaParede.width - texturaX - 1;
                }

                Rectangle origem = {
                    static_cast<float>(texturaX),
                    0.0f,
                    1.0f,
                    static_cast<float>(
                        texturaParede.height)
                };

                Rectangle destino = {
                    static_cast<float>(x),
                    static_cast<float>(inicioParede),
                    1.0f,
                    static_cast<float>(
                        fimParede - inicioParede)
                };

                float brilho =
                    255.0f /
                    (1.0f + resultado.distancia * 0.15f);

                if (brilho < 70.0f)
                    brilho = 70.0f;

                if (resultado.lado == 1)
                    brilho *= 0.75f;

                unsigned char intensidade =
                    static_cast<unsigned char>(brilho);

                Color iluminacao = {
                    intensidade,
                    intensidade,
                    intensidade,
                    255
                };

                DrawTexturePro(
                    texturaParede,
                    origem,
                    destino,
                    Vector2{0.0f, 0.0f},
                    0.0f,
                    iluminacao);
            }
        }
    }

    // Libera os recursos utilizados pelo renderer.
    void liberar()
    {
        if (texturaPiso.data != nullptr)
        {
            UnloadImage(texturaPiso);
            texturaPiso = {};
        }

        if (texturaTeto.data != nullptr)
        {
            UnloadImage(texturaTeto);
            texturaTeto = {};
        }

        if (pisoRenderizado.id != 0)
        {
            UnloadTexture(pisoRenderizado);
            pisoRenderizado = {};
        }

        if (tetoRenderizado.id != 0)
        {
            UnloadTexture(tetoRenderizado);
            tetoRenderizado = {};
        }

        pisoDisponivel = false;
        tetoDisponivel = false;
    }
};

#endif
