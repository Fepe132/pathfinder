#pragma once

#include <string>
#include <vector>

#include "grid.hpp"

struct SearchResult {
    std::string algorithm;
    std::vector<Point> path;      // do início ao fim (vazio se não houver caminho)
    std::vector<bool> visited;    // células expandidas pelo algoritmo
    int totalCost = 0;            // soma dos custos das células do caminho
    int nodesExpanded = 0;
    double microseconds = 0.0;

    bool found() const { return !path.empty(); }
};

// Busca em largura: menor número de passos, ignora o custo da lama.
SearchResult bfs(const Grid& grid, Point start, Point goal);

// Dijkstra: menor custo total, explora em todas as direções.
SearchResult dijkstra(const Grid& grid, Point start, Point goal);

// A*: menor custo total, guiado pela heurística de distância Manhattan.
SearchResult aStar(const Grid& grid, Point start, Point goal);
