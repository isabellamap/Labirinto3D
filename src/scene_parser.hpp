#ifndef SCENE_PARSER_HPP
#define SCENE_PARSER_HPP

#include "scene.hpp"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>
#include <queue>

class SceneParser
{
private:

    static std::string trim(const std::string& texto)
    {
        size_t inicio = texto.find_first_not_of(" \t\r");

        if (inicio == std::string::npos)
            return "";

        size_t fim = texto.find_last_not_of(" \t\r");

        return texto.substr(inicio, fim - inicio + 1);
    }

    static CorRGB lerCor(const std::string& texto)
    {
        std::stringstream ss(texto);
        std::string parte;
        std::vector<int> valores;

        while (std::getline(ss, parte, ','))
        {
            parte = trim(parte);

            if (parte.empty())
                throw std::runtime_error("Valor de cor vazio.");

            for (char c : parte)
            {
                if (!std::isdigit(static_cast<unsigned char>(c)))
                    throw std::runtime_error("Cor RGB invalida.");
            }

            int valor;

            try
            {
                valor = std::stoi(parte);
            }
            catch (...)
            {
                throw std::runtime_error("Valor RGB invalido.");
            }

            if (valor < 0 || valor > 255)
                throw std::runtime_error(
                    "Cor RGB deve estar entre 0 e 255.");

            valores.push_back(valor);
        }

        if (valores.size() != 3)
            throw std::runtime_error(
                "A cor precisa ter tres valores RGB.");

        return {valores[0], valores[1], valores[2]};
    }

    static void validarConfiguracoes(
        const Scene& cena,
        bool NO, bool SO, bool WE, bool EA,
        bool F, bool C)
    {
        if (!NO || !SO || !WE || !EA || !F || !C)
        {
            throw std::runtime_error(
                "Faltam configuracoes obrigatorias no arquivo .cub.");
        }
    }

    // Verifica se o arquivo da textura existe e pode ser aberto.
    static void validarTextura(
        const std::string& identificador,
        const std::string& caminho)
    {
        std::ifstream arquivoTextura(caminho);

        if (!arquivoTextura.is_open())
        {
            throw std::runtime_error(
                "Nao foi possivel abrir a textura " +
                identificador + ": " + caminho);
        }
    }

    static bool ehLinhaMapa(const std::string& linha)
    {
        std::string conteudo = trim(linha);

        if (conteudo.empty())
            return false;

        char primeiro = conteudo[0];

        return primeiro == '0' || primeiro == '1';
    }

    static void validarMapa(Scene& cena)
    {
        if (cena.mapa.empty())
            throw std::runtime_error("Mapa nao encontrado.");

        int quantidadeJogadores = 0;

        for (int y = 0; y < static_cast<int>(cena.mapa.size()); y++)
        {
            for (int x = 0; x < static_cast<int>(cena.mapa[y].size()); x++)
            {
                char& caractere = cena.mapa[y][x];

                if (caractere == 'N' || caractere == 'S' ||
                    caractere == 'E' || caractere == 'W')
                {
                    quantidadeJogadores++;

                    cena.jogador = {x, y, caractere};

                    caractere = '0';
                }
                else if (caractere != '0' &&
                         caractere != '1' &&
                         caractere != ' ')
                {
                    throw std::runtime_error(
                        "Caractere invalido encontrado no mapa.");
                }
            }
        }

        if (quantidadeJogadores != 1)
        {
            throw std::runtime_error(
                "O mapa precisa ter exatamente uma posicao inicial.");
        }

        validarFechamento(cena.mapa, cena.jogador);
    }

    static void validarFechamento(
        const std::vector<std::string>& mapa,
        const JogadorInicial& jogador)
    {
        int altura = static_cast<int>(mapa.size());
        int largura = 0;

        for (const auto& linha : mapa)
        {
            if (static_cast<int>(linha.size()) > largura)
                largura = static_cast<int>(linha.size());
        }

        std::vector<std::string> area(
            altura + 2,
            std::string(largura + 2, ' ')
        );

        for (int y = 0; y < altura; y++)
        {
            for (int x = 0; x < static_cast<int>(mapa[y].size()); x++)
            {
                area[y + 1][x + 1] = mapa[y][x];
            }
        }

        std::queue<std::pair<int, int>> fila;

        std::vector<std::vector<bool>> visitado(
            altura + 2,
            std::vector<bool>(largura + 2, false)
        );

        fila.push({jogador.x + 1, jogador.y + 1});
        visitado[jogador.y + 1][jogador.x + 1] = true;

        int dx[] = {1, -1, 0, 0};
        int dy[] = {0, 0, 1, -1};

        while (!fila.empty())
        {
            auto atual = fila.front();
            fila.pop();

            int x = atual.first;
            int y = atual.second;

            for (int i = 0; i < 4; i++)
            {
                int novoX = x + dx[i];
                int novoY = y + dy[i];

                if (novoX < 0 || novoY < 0 ||
                    novoX >= largura + 2 ||
                    novoY >= altura + 2)
                    continue;

                if (visitado[novoY][novoX])
                    continue;

                char celula = area[novoY][novoX];

                if (celula == ' ')
                {
                    throw std::runtime_error(
                        "Mapa aberto: existe uma passagem sem parede.");
                }

                if (celula == '0')
                {
                    visitado[novoY][novoX] = true;
                    fila.push({novoX, novoY});
                }
            }
        }
    }

public:

    static Scene carregar(const std::string& caminho)
    {
        std::ifstream arquivo(caminho);

        if (!arquivo.is_open())
        {
            throw std::runtime_error(
                "Nao foi possivel abrir o arquivo: " + caminho);
        }

        Scene cena{};

        std::string linha;
        bool iniciouMapa = false;

        bool NO = false;
        bool SO = false;
        bool WE = false;
        bool EA = false;
        bool F = false;
        bool C = false;

        while (std::getline(arquivo, linha))
        {
            if (!iniciouMapa)
            {
                std::string conteudo = trim(linha);

                if (conteudo.empty())
                    continue;

                if (ehLinhaMapa(linha))
                {
                    iniciouMapa = true;
                    cena.mapa.push_back(linha);
                    continue;
                }

                std::stringstream ss(conteudo);
                std::string identificador;
                ss >> identificador;

                if (identificador == "NO")
                {
                    if (NO)
                        throw std::runtime_error("Textura NO duplicada.");

                    if (!(ss >> cena.texturaNO))
                        throw std::runtime_error("Caminho da textura NO ausente.");

                    NO = true;
                }
                else if (identificador == "SO")
                {
                    if (SO)
                        throw std::runtime_error("Textura SO duplicada.");

                    if (!(ss >> cena.texturaSO))
                        throw std::runtime_error("Caminho da textura SO ausente.");

                    SO = true;
                }
                else if (identificador == "WE")
                {
                    if (WE)
                        throw std::runtime_error("Textura WE duplicada.");

                    if (!(ss >> cena.texturaWE))
                        throw std::runtime_error("Caminho da textura WE ausente.");

                    WE = true;
                }
                else if (identificador == "EA")
                {
                    if (EA)
                        throw std::runtime_error("Textura EA duplicada.");

                    if (!(ss >> cena.texturaEA))
                        throw std::runtime_error("Caminho da textura EA ausente.");

                    EA = true;
                }
                else if (identificador == "F")
                {
                    if (F)
                        throw std::runtime_error("Cor do chao duplicada.");

                    std::string valores;
                    std::getline(ss, valores);

                    cena.corChao = lerCor(valores);
                    F = true;
                }
                else if (identificador == "C")
                {
                    if (C)
                        throw std::runtime_error("Cor do teto duplicada.");

                    std::string valores;
                    std::getline(ss, valores);

                    cena.corTeto = lerCor(valores);
                    C = true;
                }
                else
                {
                    throw std::runtime_error(
                        "Configuracao desconhecida: " + identificador);
                }

                std::string extra;

                if ((identificador == "NO" || identificador == "SO" ||
                     identificador == "WE" || identificador == "EA") &&
                    (ss >> extra))
                {
                    throw std::runtime_error(
                        "Configuracao possui argumentos extras: " +
                        identificador);
                }
            }
            else
            {
                if (!trim(linha).empty())
                    cena.mapa.push_back(linha);
            }
        }

        validarConfiguracoes(cena, NO, SO, WE, EA, F, C);

        // Valida as quatro texturas antes de considerar a cena carregada.
        validarTextura("NO", cena.texturaNO);
        validarTextura("SO", cena.texturaSO);
        validarTextura("WE", cena.texturaWE);
        validarTextura("EA", cena.texturaEA);

        validarMapa(cena);

        return cena;
    }
};

#endif