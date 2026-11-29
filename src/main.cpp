#include "raylib.h"
#include "scene_parser.hpp"
#include "texture_manager.hpp"
#include "raycaster_engine.hpp"
#include "renderer.hpp"
#include "player.hpp"
#include "sprite_renderer.hpp"

#include <iostream>
#include <vector>
#include <exception>
#include <algorithm>
#include <cmath>

int main()
{
    const int LARGURA_TELA = 800;
    const int ALTURA_TELA = 600;

    const int ORIGEM_X = 150;
    const int ORIGEM_Y = 100;
    const int TAMANHO_CELULA = 50;

    Scene cena;

    try
    {
        cena = SceneParser::carregar("mapa.cub");
        std::cout << "Cenario carregado com sucesso!" << std::endl;
    }
    catch (const std::exception &erro)
    {
        std::cerr << "Erro ao carregar o cenario: "
                  << erro.what() << std::endl;
        return 1;
    }

    const int PORTAO_X = 18;
    const int PORTAO_Y = 1;

    if (PORTAO_Y >= static_cast<int>(cena.mapa.size()) ||
        PORTAO_X >= static_cast<int>(cena.mapa[PORTAO_Y].size()) ||
        cena.mapa[PORTAO_Y][PORTAO_X] != '0')
    {
        std::cerr << "Erro: posicao do portao invalida!" << std::endl;
        return 1;
    }

    cena.mapa[PORTAO_Y][PORTAO_X] = '1';

    InitWindow(
        LARGURA_TELA,
        ALTURA_TELA,
        "O Labirinto das Ruinas");

    Texture2D fundoMenu = LoadTexture(
        "assets/textures/menu_fundo.png");

    if (fundoMenu.id == 0)
    {
        std::cerr << "Erro ao carregar o fundo do menu!"
                  << std::endl;
    }
    else
    {
        std::cout << "Fundo do menu carregado com sucesso!"
                  << std::endl;
    }

    TextureManager texturas;

    if (!texturas.carregar(
            cena.texturaNO,
            cena.texturaSO,
            cena.texturaWE,
            cena.texturaEA))
    {
        std::cout << "Erro ao carregar as texturas!" << std::endl;

        texturas.liberar();

        if (fundoMenu.id != 0)
            UnloadTexture(fundoMenu);

        CloseWindow();
        return 1;
    }

    std::cout << "Texturas carregadas com sucesso!" << std::endl;

    SetTargetFPS(60);

    float velocidade = 90.0f;
    float velocidadeRotacao = 2.0f;

    RaycasterEngine raycaster(
        ORIGEM_X,
        ORIGEM_Y,
        TAMANHO_CELULA,
        cena.mapa);

    Renderer renderer(
        LARGURA_TELA,
        ALTURA_TELA);

    Player jogador(
        ORIGEM_X,
        ORIGEM_Y,
        TAMANHO_CELULA,
        cena.mapa,
        cena.jogador.x,
        cena.jogador.y,
        cena.jogador.direcao);

    SpriteRenderer spriteRenderer(
        LARGURA_TELA,
        ALTURA_TELA,
        TAMANHO_CELULA);

    // 0 = tocha
    // 1 = cristal
    // 2 = armadura
    // 3 = chave dourada
    // 4 = portao medieval
    // 5 = arco gotico

    std::vector<Decoracao> decoracoes = {

        // TOCHAS - CORREDOR SUPERIOR
        {{325.0f, 155.0f}, 0},
        {{325.0f, 195.0f}, 0},

        {{925.0f, 155.0f}, 0},
        {{925.0f, 195.0f}, 0},

        // TOCHAS - CORREDOR INFERIOR
        {{475.0f, 755.0f}, 0},
        {{475.0f, 795.0f}, 0},

        {{775.0f, 755.0f}, 0},
        {{775.0f, 795.0f}, 0},

        {{925.0f, 755.0f}, 0},
        {{925.0f, 795.0f}, 0},

        // CRISTAIS - ESPACOS LIVRES
        {{875.0f, 525.0f}, 1},
        {{625.0f, 725.0f}, 1},
        {{325.0f, 575.0f}, 1},

        // ARMADURAS - PROXIMAS DAS PAREDES
        {{855.0f, 325.0f}, 2},
        {{325.0f, 795.0f}, 2},
        {{675.0f, 695.0f}, 2},

        // CHAVE DOURADA
        {{1075.0f, 775.0f}, 3},

        // PORTAO MEDIEVAL
        {{1025.0f, 175.0f}, 4},

        // ARCOS GOTICOS
        {{425.0f, 775.0f}, 5},
        {{725.0f, 775.0f}, 5},
        {{625.0f, 175.0f}, 5},
        {{825.0f, 175.0f}, 5},
        {{425.0f, 475.0f}, 5},
        {{925.0f, 475.0f}, 5}
    };

    bool chaveColetada = false;
    bool portaoAberto = false;
    bool venceu = false;
    bool avisoSemChave = false;

    Color corChao = {
        static_cast<unsigned char>(cena.corChao.r),
        static_cast<unsigned char>(cena.corChao.g),
        static_cast<unsigned char>(cena.corChao.b),
        255};

    Color corTeto = {
        static_cast<unsigned char>(cena.corTeto.r),
        static_cast<unsigned char>(cena.corTeto.g),
        static_cast<unsigned char>(cena.corTeto.b),
        255};

    bool modo3D = false;
    bool menuInicial = true;
    bool telaInstrucoes = false;

    while (!WindowShouldClose())
    {
        // MENU INICIAL
        if (menuInicial)
        {
            Rectangle botaoIniciar = {140, 286, 225, 47};
            Rectangle botaoInstrucoes = {140, 335, 225, 47};
            Rectangle botaoSair = {140, 383, 225, 47};
            Rectangle botaoVoltar = {275, 465, 250, 55};

            Vector2 mouse = GetMousePosition();

            // TELA COMO JOGAR
            if (telaInstrucoes)
            {
                if (CheckCollisionPointRec(mouse, botaoVoltar) &&
                    IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    telaInstrucoes = false;
                }

                if (IsKeyPressed(KEY_ESCAPE))
                {
                    telaInstrucoes = false;
                }

                BeginDrawing();
                ClearBackground(BLACK);

                DrawRectangleGradientV(
                    0, 0,
                    LARGURA_TELA,
                    ALTURA_TELA,
                    (Color){35, 25, 45, 255},
                    (Color){8, 8, 15, 255});

                DrawRectangleLinesEx(
                    (Rectangle){25, 25, 750, 550},
                    3,
                    GOLD);

                DrawText("COMO JOGAR", 270, 75, 35, GOLD);

                DrawText("MOVIMENTACAO", 100, 160, 22, GOLD);
                DrawText("W - Andar para frente", 120, 195, 19, RAYWHITE);
                DrawText("S - Andar para tras", 120, 225, 19, RAYWHITE);
                DrawText("A - Andar para a esquerda", 120, 255, 19, RAYWHITE);
                DrawText("D - Andar para a direita", 120, 285, 19, RAYWHITE);

                DrawText("CONTROLES", 440, 160, 22, GOLD);
                DrawText("Setas - Girar a camera", 440, 195, 17, RAYWHITE);
                DrawText("E - Interagir com o portao", 440, 225, 17, RAYWHITE);
                DrawText("M - Visualizar mapa 2D", 440, 255, 17, RAYWHITE);
                DrawText("V - Visualizar modo 3D", 440, 285, 17, RAYWHITE);

                DrawText("OBJETIVO", 100, 345, 22, GOLD);
                DrawText(
                    "Explore as ruinas e encontre a chave dourada.",
                    100, 380, 18, RAYWHITE);

                DrawText(
                    "Use a chave no portao para escapar!",
                    100, 410, 18, RAYWHITE);

                DrawRectangleRec(
                    botaoVoltar,
                    CheckCollisionPointRec(mouse, botaoVoltar)
                        ? (Color){125, 85, 35, 255}
                        : (Color){65, 45, 30, 255});

                DrawRectangleLinesEx(botaoVoltar, 2, GOLD);

                DrawText("VOLTAR", 355, 480, 22, RAYWHITE);

                EndDrawing();
                continue;
            }

            bool mouseSobreIniciar =
                CheckCollisionPointRec(mouse, botaoIniciar);

            bool mouseSobreInstrucoes =
                CheckCollisionPointRec(mouse, botaoInstrucoes);

            bool mouseSobreSair =
                CheckCollisionPointRec(mouse, botaoSair);

            if ((mouseSobreIniciar &&
                 IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ||
                IsKeyPressed(KEY_ENTER))
            {
                menuInicial = false;
            }

            if (mouseSobreInstrucoes &&
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                telaInstrucoes = true;
            }

            if (mouseSobreSair &&
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                break;
            }

            // DESENHA O MENU PRINCIPAL.
            BeginDrawing();
            ClearBackground(BLACK);

            if (fundoMenu.id != 0)
            {
                float larguraDesenho = 800.0f;
                float alturaDesenho =
                    larguraDesenho *
                    ((float)fundoMenu.height / fundoMenu.width);

                Rectangle origem = {
                    0,
                    0,
                    (float)fundoMenu.width,
                    (float)fundoMenu.height};

                Rectangle destino = {
                    0,
                    (ALTURA_TELA - alturaDesenho) / 2.0f,
                    larguraDesenho,
                    alturaDesenho};

                DrawTexturePro(
                    fundoMenu,
                    origem,
                    destino,
                    (Vector2){0, 0},
                    0,
                    WHITE);
            }
            else
            {
                DrawRectangleGradientV(
                    0, 0,
                    LARGURA_TELA,
                    ALTURA_TELA,
                    (Color){35, 25, 45, 255},
                    (Color){8, 8, 15, 255});
            }

            if (mouseSobreIniciar)
            {
                DrawRectangleRec(botaoIniciar, Fade(GOLD, 0.12f));
                DrawRectangleLinesEx(botaoIniciar, 2, GOLD);
            }

            if (mouseSobreInstrucoes)
            {
                DrawRectangleRec(botaoInstrucoes, Fade(GOLD, 0.12f));
                DrawRectangleLinesEx(botaoInstrucoes, 2, GOLD);
            }

            if (mouseSobreSair)
            {
                DrawRectangleRec(botaoSair, Fade(RED, 0.12f));
                DrawRectangleLinesEx(botaoSair, 2, GOLD);
            }

            EndDrawing();
            continue;
        }

        float tempo = GetFrameTime();

        if (IsKeyPressed(KEY_M))
            modo3D = false;

        if (IsKeyPressed(KEY_V))
            modo3D = true;

        if (!venceu)
        {
            jogador.atualizar(
                tempo,
                velocidade,
                velocidadeRotacao);
        }

        Vector2 posicaoJogador = jogador.getPosicao();
        Vector2 direcaoJogador = jogador.getDirecao();

        // COLETA DA CHAVE
        if (!chaveColetada)
        {
            float distanciaX = posicaoJogador.x - 1075.0f;
            float distanciaY = posicaoJogador.y - 775.0f;

            float distancia = sqrt(
                distanciaX * distanciaX +
                distanciaY * distanciaY);

            if (distancia < 25.0f)
            {
                chaveColetada = true;

                decoracoes.erase(
                    std::remove_if(
                        decoracoes.begin(),
                        decoracoes.end(),
                        [](const Decoracao &d)
                        {
                            return d.tipo == 3;
                        }),
                    decoracoes.end());

                std::cout << "Chave dourada coletada!" << std::endl;
            }
        }

        // DISTANCIA ATÉ O PORTAO
        float distanciaPortaoX =
            posicaoJogador.x - 1025.0f;

        float distanciaPortaoY =
            posicaoJogador.y - 175.0f;

        float distanciaPortao = sqrt(
            distanciaPortaoX * distanciaPortaoX +
            distanciaPortaoY * distanciaPortaoY);

        // INTERAÇÃO COM O PORTÃO
        if (!portaoAberto &&
            distanciaPortao < 55.0f &&
            IsKeyPressed(KEY_E))
        {
            if (chaveColetada)
            {
                portaoAberto = true;

                // Libera a passagem no mapa.
                cena.mapa[PORTAO_Y][PORTAO_X] = '0';

                // Remove o desenho do portão.
                decoracoes.erase(
                    std::remove_if(
                        decoracoes.begin(),
                        decoracoes.end(),
                        [](const Decoracao &d)
                        {
                            return d.tipo == 4;
                        }),
                    decoracoes.end());

                avisoSemChave = false;

                // FINALIZA O JOGO IMEDIATAMENTE.
                venceu = true;

                std::cout << "Portao aberto!" << std::endl;
                std::cout << "Parabens! Voce venceu o jogo!"
                          << std::endl;
            }
            else
            {
                avisoSemChave = true;

                std::cout << "Voce precisa encontrar a chave!"
                          << std::endl;
            }
        }

        BeginDrawing();
        ClearBackground(DARKGRAY);

        if (modo3D)
        {
            renderer.desenhar(
                posicaoJogador,
                direcaoJogador,
                raycaster,
                texturas.getNO(),
                texturas.getSO(),
                texturas.getWE(),
                texturas.getEA(),
                corTeto,
                corChao);

            spriteRenderer.desenhar(
                posicaoJogador,
                direcaoJogador,
                decoracoes,
                renderer.getZBuffer());
        }
        else
        {
            int quantidadeLinhas =
                static_cast<int>(cena.mapa.size());

            int quantidadeColunas = 0;

            for (const std::string &linha : cena.mapa)
            {
                quantidadeColunas = std::max(
                    quantidadeColunas,
                    static_cast<int>(linha.size()));
            }

            const float margemX = 30.0f;
            const float margemY = 100.0f;

            const float larguraDisponivel =
                LARGURA_TELA - margemX * 2;

            const float alturaDisponivel =
                ALTURA_TELA - margemY - 30.0f;

            float tamanhoVisual = std::min(
                larguraDisponivel / quantidadeColunas,
                alturaDisponivel / quantidadeLinhas);

            float larguraMapa =
                quantidadeColunas * tamanhoVisual;

            float alturaMapa =
                quantidadeLinhas * tamanhoVisual;

            float origemMapaX =
                (LARGURA_TELA - larguraMapa) / 2.0f;

            float origemMapaY =
                margemY + (alturaDisponivel - alturaMapa) / 2.0f;

            // DESENHA O MAPA
            for (int y = 0; y < quantidadeLinhas; y++)
            {
                for (int x = 0;
                     x < static_cast<int>(cena.mapa[y].size());
                     x++)
                {
                    float posX =
                        origemMapaX + x * tamanhoVisual;

                    float posY =
                        origemMapaY + y * tamanhoVisual;

                    Rectangle celula = {
                        posX,
                        posY,
                        tamanhoVisual,
                        tamanhoVisual};

                    if (cena.mapa[y][x] == '1')
                        DrawRectangleRec(celula, DARKBROWN);
                    else
                        DrawRectangleRec(celula, LIGHTGRAY);

                    DrawRectangleLinesEx(celula, 1.0f, BLACK);
                }
            }

            // POSIÇÃO DO JOGADOR NO MAPA 2D
            Vector2 jogador2D = {
                origemMapaX +
                    ((posicaoJogador.x - ORIGEM_X) /
                     TAMANHO_CELULA) *
                        tamanhoVisual,

                origemMapaY +
                    ((posicaoJogador.y - ORIGEM_Y) /
                     TAMANHO_CELULA) *
                        tamanhoVisual};

            Vector2 perpendicular = {
                -direcaoJogador.y,
                direcaoJogador.x};

            float tamanhoJogador = tamanhoVisual * 0.25f;

            Vector2 ponta = {
                jogador2D.x + direcaoJogador.x * tamanhoJogador,
                jogador2D.y + direcaoJogador.y * tamanhoJogador};

            Vector2 parteSuperior = {
                jogador2D.x -
                    direcaoJogador.x * tamanhoJogador * 0.7f -
                    perpendicular.x * tamanhoJogador * 0.7f,

                jogador2D.y -
                    direcaoJogador.y * tamanhoJogador * 0.7f -
                    perpendicular.y * tamanhoJogador * 0.7f};

            Vector2 parteInferior = {
                jogador2D.x -
                    direcaoJogador.x * tamanhoJogador * 0.7f +
                    perpendicular.x * tamanhoJogador * 0.7f,

                jogador2D.y -
                    direcaoJogador.y * tamanhoJogador * 0.7f +
                    perpendicular.y * tamanhoJogador * 0.7f};

            DrawTriangle(
                ponta,
                parteSuperior,
                parteInferior,
                BLUE);

            // DESENHA AS DECORAÇÕES NO MAPA 2D
            for (const Decoracao &decoracao : decoracoes)
            {
                Color cor = GOLD;

                if (decoracao.tipo == 1)
                    cor = SKYBLUE;
                else if (decoracao.tipo == 2)
                    cor = GRAY;
                else if (decoracao.tipo == 4)
                    cor = BROWN;

                Vector2 decoracao2D = {
                    origemMapaX +
                        ((decoracao.posicao.x - ORIGEM_X) /
                         TAMANHO_CELULA) *
                            tamanhoVisual,

                    origemMapaY +
                        ((decoracao.posicao.y - ORIGEM_Y) /
                         TAMANHO_CELULA) *
                            tamanhoVisual};

                DrawCircle(
                    static_cast<int>(decoracao2D.x),
                    static_cast<int>(decoracao2D.y),
                    tamanhoVisual * 0.15f,
                    cor);
            }
        }

        // INTERFACE DO JOGO
        DrawText(
            "O LABIRINTO DAS RUINAS",
            250, 30, 25, RAYWHITE);

        if (chaveColetada)
        {
            DrawText(
                "CHAVE: COLETADA",
                20, 560, 20, GOLD);
        }
        else
        {
            DrawText(
                "CHAVE: NAO COLETADA",
                20, 560, 20, RAYWHITE);
        }

        if (!portaoAberto && distanciaPortao < 100.0f)
        {
            if (chaveColetada)
            {
                DrawText(
                    "PRESSIONE E PARA ABRIR O PORTAO",
                    170, 520, 18, GOLD);
            }
            else
            {
                DrawText(
                    "ENCONTRE A CHAVE PARA ABRIR O PORTAO",
                    130, 520, 18, RAYWHITE);
            }
        }

        if (avisoSemChave && !chaveColetada)
        {
            DrawText(
                "VOCE PRECISA DA CHAVE DOURADA!",
                200, 485, 20, GOLD);
        }

        // TELA DE VITÓRIA
        if (venceu)
        {
            DrawRectangle(
                0, 0,
                LARGURA_TELA,
                ALTURA_TELA,
                Fade(BLACK, 0.85f));

            DrawText(
                "VITORIA!",
                285, 190, 55, GOLD);

            DrawText(
                "VOCE ESCAPOU DAS RUINAS!",
                180, 280, 25, RAYWHITE);

            DrawText(
                "Parabens, aventureiro!",
                250, 340, 20, LIGHTGRAY);

            DrawText(
                "PRESSIONE ESC PARA SAIR",
                220, 430, 18, GOLD);
        }

        EndDrawing();
    }

    // LIBERA OS RECURSOS
    if (fundoMenu.id != 0)
        UnloadTexture(fundoMenu);

    renderer.liberar();

    texturas.liberar();

    CloseWindow();

    return 0;
}
