# 🧭 pathfinder

Gerador de labirintos e comparador de algoritmos de busca de caminho (**BFS**, **Dijkstra** e **A\***), escrito em **C++17** e rodando direto no terminal com saída colorida.

![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Algoritmos](https://img.shields.io/badge/Algoritmos-BFS%20%7C%20Dijkstra%20%7C%20A*-a855f7?style=for-the-badge)
![Testes](https://img.shields.io/badge/testes-12%20passando-22c55e?style=for-the-badge)

```text
== A* ==
██████████████████████████████████████████████████
██S ● ● ██● ● ● ██                          ██  ██
██████● ██● ██● ██████████████  ██~ ██████  ██~ ██
██  ██● ██● ██● ● ● · · · · ██  ██~ ██  ██      ██
██  ██● ██● ██████● ██~ ██· ██████  ██~ ██████~ ██
██  ██● ● ● ██~ · ● · · ██· ██● ● ● ● ● ● ● ● · ██
██  ██████████~ ██● ██████· ██● ██████· ████● ████
██            · ██● ● · ~ ~ ██● ~ · ██· ██  ● ● ██
██  ████████████████● ████████● ██· ██· ██████● ██
██~         · · · · ● ● ● ● ● ● ██· · · · · · E ██
██████████████████████████████████████████████████
```

`S` início · `E` fim · `●` caminho encontrado · `~` lama (custo 5) · `·` células exploradas

## 📊 Resultado da comparação

Labirinto padrão (41×21, semente 42):

| Algoritmo | Passos | Custo | Nós expandidos |
|---|---:|---:|---:|
| BFS | **68** | 108 | 409 |
| Dijkstra | 74 | **98** | 413 |
| A* | 74 | **98** | **317** |

- O **BFS** encontra o caminho com **menos passos**, mas atravessa a lama sem se importar com o custo.
- O **Dijkstra** encontra o caminho **mais barato**, mas explora o mapa em todas as direções.
- O **A\*** chega ao mesmo custo ótimo do Dijkstra expandindo **~23% menos nós**, porque a heurística (distância Manhattan) puxa a busca na direção do objetivo.

## 🚀 Como rodar

```bash
git clone https://github.com/Fepe132/pathfinder.git
cd pathfinder
make
./pathfinder                 # compara os 3 algoritmos
./pathfinder -w 61 -h 31     # labirinto maior
./pathfinder -s 7 -a astar   # outra semente, só o A*
make test                    # roda os testes
```

| Opção | Descrição |
|---|---|
| `-w <n>` / `-h <n>` | largura e altura (5 a 201) |
| `-s <n>` | semente do gerador aleatório (mesmo número = mesmo labirinto) |
| `-a <nome>` | `bfs`, `dijkstra` ou `astar` |
| `--no-color` | desativa as cores ANSI |

## 🧠 Como funciona

**Geração do labirinto** (`src/grid.cpp`)
1. *Backtracking recursivo* (DFS aleatória com pilha explícita) cria um labirinto perfeito, onde existe exatamente um caminho entre quaisquer dois pontos.
2. Cerca de 8% das paredes internas são removidas para criar **ciclos**, ou seja, caminhos alternativos.
3. Cerca de 15% do chão vira **lama** (custo 5), o que faz o caminho mais curto e o mais barato serem diferentes.

**Busca** (`src/pathfinding.cpp`)
- **BFS**: fila FIFO, `O(V + E)`.
- **Dijkstra** e **A\***: compartilham a mesma implementação com `std::priority_queue`. O Dijkstra é simplesmente o A\* com heurística zero. Complexidade `O((V + E) log V)`.

## 🧪 Testes

`tests/test_pathfinding.cpp` verifica, sem bibliotecas externas:
- se os caminhos são válidos (contíguos, sem atravessar paredes);
- se o BFS minimiza passos e o Dijkstra minimiza custo num mapa construído à mão;
- a detecção de objetivo inalcançável;
- em 50 labirintos aleatórios: que todos são conexos, que A\* e Dijkstra empatam no custo e que o A\* nunca expande mais nós.

## 📁 Estrutura

```
pathfinder/
├── src/
│   ├── main.cpp          # CLI, renderização e tabela comparativa
│   ├── grid.hpp/.cpp     # mapa e gerador de labirintos
│   └── pathfinding.hpp/.cpp  # BFS, Dijkstra e A*
├── tests/
│   └── test_pathfinding.cpp
└── Makefile
```

---

Feito por **Luís Felipe** · [LinkedIn](https://www.linkedin.com/in/felipe-guimar%C3%A3es-449a1723b)
