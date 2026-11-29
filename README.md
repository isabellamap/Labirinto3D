# 🏰 O Labirinto das Ruínas

Um jogo de exploração em primeira pessoa ambientado em um castelo medieval em ruínas, desenvolvido em **C++** utilizando a biblioteca **Raylib** e a técnica de **Raycasting**.

O objetivo do jogador é explorar os corredores do castelo, encontrar a chave dourada e utilizá-la para abrir o portão de saída.

## 🎮 Sobre o projeto

O Labirinto das Ruínas é um projeto acadêmico desenvolvido para a disciplina de Programação Orientada a Objetos.

O jogo utiliza Raycasting para criar uma perspectiva tridimensional a partir de um mapa bidimensional, permitindo que o jogador explore um ambiente com paredes texturizadas, corredores e elementos decorativos.

A ambientação foi inspirada em castelos medievais, com pedras antigas, tochas, cristais mágicos, armaduras e elementos góticos.

## ✨ Funcionalidades implementadas

- Visualização em primeira pessoa utilizando Raycasting.
- Renderização de paredes com texturas.
- Texturas de chão e teto.
- Movimentação do jogador pelo cenário.
- Rotação da câmera.
- Sistema de colisão com as paredes.
- Mapa carregado por meio de arquivo `.cub`.
- Menu inicial com opções de iniciar, instruções e sair.
- Tela com instruções de controle.
- Alternância entre visualização 2D e 3D.
- Elementos decorativos, como tochas, cristais, armaduras e arcos góticos.
- Sistema de coleta da chave dourada.
- Portão de saída que pode ser aberto após encontrar a chave.
- Tela de vitória ao concluir o objetivo.

## 🕹️ Controles

| Tecla | Ação |
|---|---|
| W | Movimentar para frente |
| S | Movimentar para trás |
| A | Movimentar para a esquerda |
| D | Movimentar para a direita |
| ← → | Girar a câmera |
| E | Interagir com objetos |
| M | Alternar para o mapa 2D |
| V | Alternar para a visão 3D |

## 🛠️ Tecnologias utilizadas

- **C++:** linguagem de programação.
- **Raylib:** biblioteca utilizada para gráficos, janela, entrada e renderização.
- **CMake:** ferramenta de configuração e compilação do projeto.
- **Git e GitHub:** controle de versão e colaboração.

## 📁 Estrutura do projeto

```text
Projeto Labirinto3D/
│
├── assets/
│   └── textures/
│       └── Texturas utilizadas no jogo
│
├── src/
│   ├── main.cpp
│   ├── mapa.hpp
│   ├── texture_manager.hpp
│   ├── raycaster_engine.hpp
│   ├── renderer.hpp
│   ├── player.hpp
│   ├── sprite_renderer.hpp
│   ├── scene.hpp
│   └── scene_parser.hpp
│
├── CMakeLists.txt
├── mapa.cub
├── teste_dda.cpp
├── teste_parser.cpp
└── README.md
```

## 💻 Como executar o projeto

### Pré-requisitos

Antes de executar, é necessário ter instalado:

- Compilador C++ com suporte ao C++17.
- CMake.
- Biblioteca Raylib configurada para ser localizada pelo CMake.

### Windows / Linux

1. Instale um compilador C++ compatível com seu sistema.
2. Instale o CMake.
3. Instale e configure a biblioteca Raylib.
4. Abra o terminal na pasta principal do projeto.

**1. Configure o projeto:**

```bash
cmake -S . -B build
```

**2. Compile:**

```bash
cmake --build build
```

**3. Execute:**

No Windows:

```bash
.\build\ProjetoLabirinto3D.exe
```

No Linux:

```bash
./build/ProjetoLabirinto3D
```

## 👥 Integrantes

**Isabella Sobral**
- Desenvolvimento do sistema de Raycasting.
- Gerenciamento e renderização de texturas.
- Renderização do cenário 3D.
- Implementação dos elementos decorativos.
- Sistema de chave, portão e vitória.

**João Victor**
- Desenvolvimento e integração das funcionalidades relacionadas à leitura e validação do mapa, câmera, movimentação, colisões e fluxo do jogo.

*As responsabilidades e funcionalidades serão atualizadas conforme a integração das contribuições da equipe.*

## 📌 Status do projeto

Projeto em desenvolvimento, com a estrutura principal do jogo e suas funcionalidades de exploração e renderização implementadas. A integração e os ajustes finais das contribuições da equipe continuam em andamento.

---

Desenvolvido como projeto acadêmico da disciplina de Programação Orientada a Objetos.
