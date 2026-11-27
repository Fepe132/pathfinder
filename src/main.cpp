// pathfinder - gera um labirinto e compara BFS, Dijkstra e A* no terminal.
// Autor: Luís Felipe Guimarães Silva

#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "grid.hpp"
#include "pathfinding.hpp"

namespace {

bool gColor = true;

const char* color(const char* code) { return gColor ? code : ""; }

void render(const Grid& grid, const SearchResult& r, Point start, Point goal) {
    std::vector<bool> onPath(grid.width() * grid.height(), false);
    for (Point p : r.path) onPath[grid.index(p)] = true;

    const char* reset = color("\033[0m");

    for (int y = 0; y < grid.height(); ++y) {
        for (int x = 0; x < grid.width(); ++x) {
            Point p{x, y};
            int i = grid.index(p);
            if (p == start)                        std::cout << color("\033[1;32m") << "S " << reset;
            else if (p == goal)                    std::cout << color("\033[1;31m") << "E " << reset;
            else if (grid.at(p) == Cell::Wall)     std::cout << color("\033[47m") << (gColor ? "  " : "██") << reset;
            else if (onPath[i])                    std::cout << color("\033[1;95m") << "● " << reset;
            else if (grid.at(p) == Cell::Mud)      std::cout << color("\033[33m") << "~ " << reset;
            else if (r.visited[i])                 std::cout << color("\033[36m") << "· " << reset;
            else                                   std::cout << "  ";
        }
        std::cout << '\n';
    }
}

void printTable(const std::vector<SearchResult>& results) {
    std::cout << "\n┌────────────┬─────────┬────────┬───────────────┬────────────┐\n"
              << "│ Algoritmo  │ Passos  │ Custo  │ Nós expandidos│ Tempo (µs) │\n"
              << "├────────────┼─────────┼────────┼───────────────┼────────────┤\n";
    for (const auto& r : results) {
        std::cout << "│ " << std::left << std::setw(11) << r.algorithm
                  << "│ " << std::right << std::setw(7) << (r.found() ? r.path.size() - 1 : 0)
                  << " │ " << std::setw(6) << r.totalCost
                  << " │ " << std::setw(13) << r.nodesExpanded
                  << " │ " << std::setw(10) << std::fixed << std::setprecision(1) << r.microseconds
                  << " │\n";
    }
    std::cout << "└────────────┴─────────┴────────┴───────────────┴────────────┘\n";
}

void usage(const char* prog) {
    std::cout << "Uso: " << prog << " [opções]\n"
              << "  -w <n>       largura do labirinto (padrão 41)\n"
              << "  -h <n>       altura do labirinto (padrão 21)\n"
              << "  -s <n>       semente aleatória (padrão 42)\n"
              << "  -a <nome>    mostra só um algoritmo: bfs | dijkstra | astar\n"
              << "  --no-color   desativa cores ANSI\n"
              << "  --help       mostra esta ajuda\n";
}

}  // namespace

int main(int argc, char** argv) {
    int width = 41, height = 21;
    unsigned seed = 42;
    std::string only;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        auto next = [&]() -> const char* {
            if (i + 1 >= argc) { usage(argv[0]); std::exit(1); }
            return argv[++i];
        };
        if (arg == "-w") width = std::atoi(next());
        else if (arg == "-h") height = std::atoi(next());
        else if (arg == "-s") seed = static_cast<unsigned>(std::strtoul(next(), nullptr, 10));
        else if (arg == "-a") only = next();
        else if (arg == "--no-color") gColor = false;
        else if (arg == "--help") { usage(argv[0]); return 0; }
        else { usage(argv[0]); return 1; }
    }

    if (width < 5 || height < 5 || width > 201 || height > 201) {
        std::cerr << "Largura e altura devem estar entre 5 e 201.\n";
        return 1;
    }

    Grid grid = generateMaze(width, height, seed);
    Point start{1, 1};
    Point goal{grid.width() - 2, grid.height() - 2};

    std::vector<SearchResult> results;
    if (only.empty() || only == "bfs")      results.push_back(bfs(grid, start, goal));
    if (only.empty() || only == "dijkstra") results.push_back(dijkstra(grid, start, goal));
    if (only.empty() || only == "astar")    results.push_back(aStar(grid, start, goal));

    if (results.empty()) {
        std::cerr << "Algoritmo desconhecido: " << only << '\n';
        return 1;
    }

    for (const auto& r : results) {
        std::cout << "\n" << color("\033[1m") << "== " << r.algorithm << " ==" << color("\033[0m") << "\n";
        render(grid, r, start, goal);
    }

    printTable(results);
    std::cout << "Legenda: S início · E fim · ● caminho · ~ lama (custo " << Grid::kMudCost
              << ") · · células exploradas\n";
    return 0;
}
