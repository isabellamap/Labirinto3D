#ifndef TEXTURE_MANAGER_HPP
#define TEXTURE_MANAGER_HPP

#include "raylib.h"
#include <string>

// Gerencia as texturas utilizadas no jogo.
class TextureManager
{
private:
    Texture2D texturaNO{};
    Texture2D texturaSO{};
    Texture2D texturaWE{};
    Texture2D texturaEA{};

public:
    // Carrega as texturas usando os caminhos do arquivo .cub.
    bool carregar(
        const std::string& caminhoNO,
        const std::string& caminhoSO,
        const std::string& caminhoWE,
        const std::string& caminhoEA)
    {
        texturaNO = LoadTexture(caminhoNO.c_str());
        texturaSO = LoadTexture(caminhoSO.c_str());
        texturaWE = LoadTexture(caminhoWE.c_str());
        texturaEA = LoadTexture(caminhoEA.c_str());

        return texturaNO.id != 0 &&
               texturaSO.id != 0 &&
               texturaWE.id != 0 &&
               texturaEA.id != 0;
    }

    Texture2D getNO() const { return texturaNO; }
    Texture2D getSO() const { return texturaSO; }
    Texture2D getWE() const { return texturaWE; }
    Texture2D getEA() const { return texturaEA; }

    // Libera a memória utilizada pelas texturas.
    void liberar()
    {
        if (texturaNO.id != 0)
        {
            UnloadTexture(texturaNO);
            texturaNO = {};
        }

        if (texturaSO.id != 0)
        {
            UnloadTexture(texturaSO);
            texturaSO = {};
        }

        if (texturaWE.id != 0)
        {
            UnloadTexture(texturaWE);
            texturaWE = {};
        }

        if (texturaEA.id != 0)
        {
            UnloadTexture(texturaEA);
            texturaEA = {};
        }
    }
};

#endif

