#include "src/scene_parser.hpp"
#include <iostream>

int main()
{
    try
    {
        Scene cena = SceneParser::carregar("mapa.cub");

        std::cout << "Cenario carregado com sucesso!\n\n";

        std::cout << "Textura NO: " << cena.texturaNO << "\n";
        std::cout << "Textura SO: " << cena.texturaSO << "\n";
        std::cout << "Textura WE: " << cena.texturaWE << "\n";
        std::cout << "Textura EA: " << cena.texturaEA << "\n";

        std::cout << "\nCor do chao: "
                  << cena.corChao.r << ", "
                  << cena.corChao.g << ", "
                  << cena.corChao.b << "\n";

        std::cout << "Cor do teto: "
                  << cena.corTeto.r << ", "
                  << cena.corTeto.g << ", "
                  << cena.corTeto.b << "\n";

        std::cout << "\nPosicao inicial: "
                  << cena.jogador.x << ", "
                  << cena.jogador.y << "\n";

        std::cout << "Direcao inicial: "
                  << cena.jogador.direcao << "\n";

        std::cout << "\nMapa:\n";

        for (const std::string& linha : cena.mapa)
        {
            std::cout << linha << "\n";
        }
    }
    catch (const std::exception& erro)
    {
        std::cerr << "Erro: " << erro.what() << "\n";
        return 1;
    }

    return 0;
}
