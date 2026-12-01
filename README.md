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
- Renderização do chão e do teto com cores configuradas no arquivo `.cub`.
- Movimentação do jogador pelo cenário.
- Rotação da câmera.
- Sistema de colisão com as paredes.
- Mapa carregado por meio de arquivo `.cub`.
- Validação das configurações e da estrutura do mapa.
- Verificação da existência dos arquivos de textura.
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
- **Visual Studio Code:** ambiente utilizado para desenvolvimento.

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

## 🧩 Arquitetura do projeto

O projeto foi organizado em diferentes componentes, separando as responsabilidades para facilitar a manutenção e a compreensão do código.

- **main.cpp:** inicialização e controle principal do jogo.
- **Player:** representa o jogador, sua posição, câmera e movimentação.
- **SceneParser:** realiza a leitura e validação do arquivo `.cub`.
- **Scene:** armazena as informações do cenário carregado.
- **RaycasterEngine:** realiza os cálculos de Raycasting para a visualização em primeira pessoa.
- **TextureManager:** gerencia o carregamento das texturas.
- **Renderer:** responsável pela renderização dos elementos do jogo.
- **SpriteRenderer:** realiza a renderização dos elementos decorativos e objetos.

## Diagrama UML

O diagrama abaixo apresenta as principais classes e estruturas
do projeto, suas responsabilidades e seus relacionamentos.

![Diagrama UML](docs/diagrama_uml.png)

## 🧪 Testes realizados

Foram considerados cenários de teste para verificar o funcionamento da leitura e validação dos arquivos `.cub`.

| Cenário | Resultado esperado |
|---|---|
| Mapa válido | Carregamento correto do cenário. |
| Mapa aberto | Rejeição do mapa por falta de fechamento. |
| Textura inexistente | Rejeição do arquivo por caminho de textura inválido. |
| Cor RGB inválida | Rejeição de valores fora do intervalo de 0 a 255. |

Os testes também permitem verificar se o programa identifica configurações inválidas antes de iniciar a execução do jogo.

**Arquivos de teste:** `teste_dda.cpp` e `teste_parser.cpp`.

## 🤖 Ferramentas de suporte utilizadas

Durante o desenvolvimento, foram utilizadas ferramentas para auxiliar na organização, implementação e verificação do projeto.

- **Visual Studio Code:** edição e organização dos arquivos do código-fonte.
- **Git e GitHub:** gerenciamento de versões, criação de branches, commits e integração das contribuições dos integrantes.
- **CMake:** configuração e compilação do projeto.
- **Ferramentas de inteligência artificial:** utilizadas como apoio para esclarecimento de dúvidas, compreensão de conceitos, identificação de possíveis erros e orientação durante o desenvolvimento.

As ferramentas foram utilizadas como suporte ao processo de aprendizagem e desenvolvimento, enquanto a implementação e integração do projeto foram realizadas pelos integrantes da equipe.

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
- Desenvolvimento do sistema de Raycasting e renderização do cenário 3D.
- Gerenciamento e aplicação das texturas.
- Implementação dos elementos decorativos e objetos do cenário.
- Desenvolvimento da mecânica de coleta da chave e abertura do portão.
- Implementação da condição de vitória e finalização do jogo.

**João Victor**
- Desenvolvimento do sistema de leitura e interpretação dos arquivos .cub.
- Implementação das validações do mapa e das configurações do cenário.
- Desenvolvimento do sistema de câmera e movimentação do jogador.
- Implementação do sistema de colisões com as paredes.
- Integração e ajustes das funcionalidades para o funcionamento do jogo.

## 📌 Status do projeto

Projeto concluído, com funcionalidades de exploração em primeira pessoa, renderização 3D por Raycasting, validação de cenários, movimentação e colisões, além do sistema de chave e portão de saída implementados.

---

Desenvolvido como projeto acadêmico da disciplina de Programação Orientada a Objetos.
