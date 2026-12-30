# Forest OpenGL

Floresta 3D interativa feita em C++ com OpenGL e GLUT, desenvolvida como trabalho (T5) da disciplina de Computação Gráfica da UFSM.

O programa gera um terreno ondulado com 50 árvores em posições, tamanhos e formatos sorteados, iluminado por um sol que gira ao redor da cena. A câmera voa pela floresta, controlada pelo mouse.

![Vista da floresta](docs/floresta.png)

## Controles

| Entrada | Ação |
| --- | --- |
| Clicar e arrastar o mouse | Gira a câmera |
| `Espaço` | Para ou retoma o movimento da câmera |
| `N` | Mostra ou esconde as normais das copas |
| `P` | Alterna entre preenchido e wireframe |
| `Esc` | Sai do programa |

A câmera começa em movimento, sempre na direção em que está olhando.

## Como compilar e executar

É preciso ter um compilador C++11, CMake 3.10 ou superior e a biblioteca FreeGLUT.

### Linux (Debian/Ubuntu)

```sh
sudo apt install build-essential cmake freeglut3-dev libglu1-mesa-dev
cmake -B build
cmake --build build
./build/forest-opengl
```

### Windows (MSYS2, terminal UCRT64)

```sh
pacman -S mingw-w64-ucrt-x86_64-{gcc,cmake,ninja,freeglut}
cmake -B build -G Ninja
cmake --build build
./build/forest-opengl.exe
```

### Code::Blocks

O projeto original, `forest-opengl.cbp`, continua disponível. Ele espera encontrar os cabeçalhos do FreeGLUT em `../include` e as bibliotecas em `../lib`, ou seja, em pastas ao lado do repositório.

## Como funciona

### Árvores

O tronco é um cilindro e a copa é sorteada entre três formatos:

- **Pinheiro:** três tetraedros empilhados.
- **Arredondada:** um icosaedro subdividido até se aproximar de uma esfera.
- **Cúpula:** um tetraedro subdividido com os vértices normalizados, o que arredonda a forma.

A subdivisão é recursiva: cada triângulo é dividido em quatro a partir dos pontos médios das arestas.

### Nível de detalhe (LOD)

A quantidade de geometria de cada árvore depende da distância até a câmera. A malha só é reconstruída quando a árvore muda de nível.

| Nível | Distância | Fatias do tronco | Triângulos por tetraedro | Triângulos por icosaedro |
| --- | --- | --- | --- | --- |
| Alto | menor que 20 | 50 | 1024 | 1280 |
| Médio | de 20 a 90 | 20 | 64 | 320 |
| Baixo | 90 ou mais | 5 | 4 | 80 |

As malhas podem ser vistas no modo wireframe:

![Floresta em wireframe](docs/wireframe.png)

### Terreno

É uma malha de 200 × 200 vértices com altura `3 · sen(0,1x) · cos(0,1z)`. As normais são calculadas pela diferença de altura entre os vértices vizinhos, e as árvores são posicionadas na altura do terreno.

### Iluminação

A cena usa a iluminação do pipeline fixo do OpenGL, com componentes ambiente, difusa e especular. A fonte de luz é pontual e acompanha a esfera amarela que representa o sol.

![Sol sobre a floresta](docs/sol.png)

As copas usam uma normal por face, calculada por produto vetorial. A tecla `N` desenha essas normais em vermelho:

![Normais das copas](docs/normais.png)

### Câmera

A direção é calculada a partir dos ângulos de yaw e pitch. A velocidade do movimento e a do sol são ajustadas pela taxa de quadros, para que não dependam do desempenho do computador.

## Estrutura do código

| Arquivo em `src/` | Responsabilidade |
| --- | --- |
| `main.cpp` | Janela, eventos, iluminação e laço de renderização |
| `Camera.h` | Posição, direção e movimento da câmera |
| `Terrain.h` | Mapa de alturas e normais do terreno |
| `Object3d.h` | Classe base dos objetos da cena |
| `ObjectsManager.h` | Renderização dos objetos e escolha do LOD |
| `Tree.h` | Árvore, composta por tronco e copa |
| `Cylinder.h`, `Tetrahedron.h`, `Icosahedron.h` | Formas geométricas |
| `Vector3.h` | Operações com vetores |
| `Frames.h` | Cálculo da taxa de quadros |

## Autoria

Desenvolvido por [Daniel Seitenfus](https://github.com/dbseitenfus). `Frames.h` é baseado no código de Cesar Tadeu Pozzer (UFSM).
