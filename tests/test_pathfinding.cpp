// Testes dos algoritmos de busca, sem dependências externas.

#include <cstdlib>
#include <iostream>
#include <string>

#include "grid.hpp"
#include "pathfinding.hpp"

static int passed = 0, failed = 0;

#define CHECK(cond, msg)                                         \
    do {                                                         \
        if (cond) { ++passed; std::cout << "  ok    " << msg << '\n'; } \
        else { ++failed; std::cout << "  FALHA " << msg << '\n'; }      \
    } while (0)

// Monta um grid a partir de strings: '#' parede, '.' chão, '~' lama.
static Grid fromStrings(const std::vector<std::string>& rows) {
    Grid g(static_cast<int>(rows[0].size()), static_cast<int>(rows.size()));
    for (int y = 0; y < g.height(); ++y)
        for (int x = 0; x < g.width(); ++x) {
            char c = rows[y][x];
            g.set({x, y}, c == '#' ? Cell::Wall : c == '~' ? Cell::Mud : Cell::Floor);
        }
    return g;
}

static bool validPath(const Grid& g, const SearchResult& r, Point s, Point e) {
    if (r.path.empty() || r.path.front() != s || r.path.back() != e) return false;
    for (size_t i = 1; i < r.path.size(); ++i) {
        int dx = std::abs(r.path[i].x - r.path[i - 1].x);
        int dy = std::abs(r.path[i].y - r.path[i - 1].y);
        if (dx + dy != 1 || !g.walkable(r.path[i])) return false;
    }
    return true;
}

int main() {
    std::cout << "Rodando testes do pathfinder...\n";

    // Caminho curto pela lama (custo 5+5+5) vs. desvio longo pelo chão.
    Grid g = fromStrings({
        "#######",
        "#.~~~.#",
        "#.###.#",
        "#.....#",
        "#######",
    });
    Point s{1, 1}, e{5, 1};

    SearchResult b = bfs(g, s, e);
    SearchResult d = dijkstra(g, s, e);
    SearchResult a = aStar(g, s, e);

    CHECK(validPath(g, b, s, e), "BFS encontra um caminho válido");
    CHECK(validPath(g, d, s, e), "Dijkstra encontra um caminho válido");
    CHECK(validPath(g, a, s, e), "A* encontra um caminho válido");
    CHECK(b.path.size() - 1 == 4, "BFS usa o menor número de passos (pela lama)");
    CHECK(b.totalCost == 16, "custo do caminho do BFS = 16");
    CHECK(d.totalCost == 8, "Dijkstra desvia da lama (custo 8)");
    CHECK(a.totalCost == d.totalCost, "A* encontra o mesmo custo ótimo que o Dijkstra");

    // Sem caminho possível.
    Grid blocked = fromStrings({
        "#####",
        "#.#.#",
        "#####",
    });
    CHECK(!bfs(blocked, {1, 1}, {3, 1}).found(), "BFS detecta objetivo inalcançável");
    CHECK(!aStar(blocked, {1, 1}, {3, 1}).found(), "A* detecta objetivo inalcançável");

    // Labirinto gerado: sempre conexo e A* nunca expande mais nós que o Dijkstra.
    bool allConnected = true, aStarBetter = true, sameCost = true;
    for (unsigned seed = 1; seed <= 50; ++seed) {
        Grid m = generateMaze(31, 21, seed);
        Point ms{1, 1}, me{m.width() - 2, m.height() - 2};
        SearchResult md = dijkstra(m, ms, me);
        SearchResult ma = aStar(m, ms, me);
        allConnected &= md.found();
        aStarBetter &= ma.nodesExpanded <= md.nodesExpanded;
        sameCost &= ma.totalCost == md.totalCost;
    }
    CHECK(allConnected, "50 labirintos gerados têm caminho do início ao fim");
    CHECK(sameCost, "A* e Dijkstra sempre empatam no custo ótimo");
    CHECK(aStarBetter, "A* expande no máximo tantos nós quanto o Dijkstra");

    std::cout << '\n' << passed << " passaram, " << failed << " falharam\n";
    return failed == 0 ? 0 : 1;
}
