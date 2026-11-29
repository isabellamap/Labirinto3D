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

    // Remove espaços do início e do final de uma linha.
    static std::string trim(const std::string& texto)
    {
        size_t inicio = texto.find_first_not_of(" \t\r");

        if (inicio == std::string::npos)
            return "";

        size_t fim = texto.find_last_not_of(" \t\r");

        return texto.substr(inicio, fim - inicio + 1);
    }

    // Lê e valida uma cor RGB.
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

            int valor = std::stoi(parte);

            if (valor < 0 || valor > 255)
                throw std::runtime_error("Cor RGB deve estar entre 0 e 255.");

            valores.push_back(valor);
        }

        if (valores.size() != 3)
            throw std::runtime_error("A cor precisa ter tres valores RGB.");

        return {valores[0], valores[1], valores[2]};
    }

    // Verifica se todas as configurações obrigatórias foram informadas.
    static void validarConfiguracoes(const Scene& cena)
    {
        if (cena.texturaNO.empty() ||
            cena.texturaSO.empty() ||
            cena.texturaWE.empty() ||
            cena.texturaEA.empty())
        {
            throw std::runtime_error("Faltam texturas obrigatorias.");
        }
    }

    // Verifica os caracteres e a posição inicial do jogador.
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

                if (caractere == 'N' ||
                    caractere == 'S' ||
                    caractere == 'E' ||
                    caractere == 'W')
                {
                    quantidadeJogadores++;

                    cena.jogador = {x, y, caractere};

                    // Depois de registrar a posição,
                    // o local passa a ser considerado espaço livre.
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

    // Verifica se o jogador consegue alcançar uma área aberta do mapa.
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

        // Cria uma área extra de espaços ao redor do mapa.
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

    // Lê o arquivo .cub e retorna os dados da cena.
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

        while (std::getline(arquivo, linha))
        {
            if (!iniciouMapa)
            {
                linha = trim(linha);

                if (linha.empty())
                    continue;

                std::stringstream ss(linha);
                std::string identificador;
                ss >> identificador;

                if (identificador == "NO")
                    ss >> cena.texturaNO;
                else if (identificador == "SO")
                    ss >> cena.texturaSO;
                else if (identificador == "WE")
                    ss >> cena.texturaWE;
                else if (identificador == "EA")
                    ss >> cena.texturaEA;
                else if (identificador == "F")
                {
                    std::string valores;
                    std::getline(ss, valores);
                    cena.corChao = lerCor(valores);
                }
                else if (identificador == "C")
                {
                    std::string valores;
                    std::getline(ss, valores);
                    cena.corTeto = lerCor(valores);
                }
                else if (identificador[0] == '1' ||
                         identificador[0] == '0' ||
                         identificador[0] == ' ')
                {
                    iniciouMapa = true;
                    cena.mapa.push_back(linha);
                }
                else
                {
                    throw std::runtime_error(
                        "Configuracao desconhecida: " + identificador);
                }
            }
            else
            {
                if (!linha.empty() && linha.find_first_not_of(" \t\r") != std::string::npos)
                    cena.mapa.push_back(linha);
            }
        }

        validarConfiguracoes(cena);
        validarMapa(cena);

        return cena;
    }
};

#endif
