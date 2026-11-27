#include "pathfinding.hpp"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <functional>
#include <limits>
#include <queue>

namespace {

using Clock = std::chrono::steady_clock;
constexpr int kInf = std::numeric_limits<int>::max();

// Reconstrói o caminho seguindo o vetor de "pais" a partir do objetivo.
void buildPath(const Grid& grid, const std::vector<int>& parent, Point start, Point goal,
               SearchResult& result) {
    int cur = grid.index(goal);
    if (parent[cur] == -1 && goal != start) return;  // objetivo inalcançável

    std::vector<Point> path;
    while (cur != -1) {
        path.push_back(grid.point(cur));
        if (grid.point(cur) == start) break;
        cur = parent[cur];
    }
    std::reverse(path.begin(), path.end());

    result.totalCost = 0;
    for (size_t i = 1; i < path.size(); ++i) result.totalCost += grid.cost(path[i]);
    result.path = std::move(path);
}

int manhattan(Point a, Point b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

// Dijkstra e A* compartilham a mesma implementação: Dijkstra é A* com heurística zero.
SearchResult bestFirst(const Grid& grid, Point start, Point goal, const std::string& name,
                       const std::function<int(Point)>& heuristic) {
    auto t0 = Clock::now();
    const size_t n = static_cast<size_t>(grid.width() * grid.height());

    SearchResult result;
    result.algorithm = name;
    result.visited.assign(n, false);

    std::vector<int> dist(n, kInf);
    std::vector<int> parent(n, -1);

    // (prioridade, índice) — menor prioridade primeiro.
    using Item = std::pair<int, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<>> open;

    dist[grid.index(start)] = 0;
    open.push({heuristic(start), grid.index(start)});

    while (!open.empty()) {
        auto [priority, idx] = open.top();
        open.pop();
        if (result.visited[idx]) continue;  // entrada antiga na fila
        result.visited[idx] = true;
        ++result.nodesExpanded;

        Point cur = grid.point(idx);
        if (cur == goal) break;

        for (Point nb : grid.neighbors(cur)) {
            int nIdx = grid.index(nb);
            int newDist = dist[idx] + grid.cost(nb);
            if (newDist < dist[nIdx]) {
                dist[nIdx] = newDist;
                parent[nIdx] = idx;
                open.push({newDist + heuristic(nb), nIdx});
            }
        }
    }

    buildPath(grid, parent, start, goal, result);
    result.microseconds =
        std::chrono::duration<double, std::micro>(Clock::now() - t0).count();
    return result;
}

}  // namespace

SearchResult bfs(const Grid& grid, Point start, Point goal) {
    auto t0 = Clock::now();
    const size_t n = static_cast<size_t>(grid.width() * grid.height());

    SearchResult result;
    result.algorithm = "BFS";
    result.visited.assign(n, false);
    std::vector<int> parent(n, -1);

    std::queue<Point> q;
    q.push(start);
    result.visited[grid.index(start)] = true;

    while (!q.empty()) {
        Point cur = q.front();
        q.pop();
        ++result.nodesExpanded;
        if (cur == goal) break;

        for (Point nb : grid.neighbors(cur)) {
            int nIdx = grid.index(nb);
            if (!result.visited[nIdx]) {
                result.visited[nIdx] = true;
                parent[nIdx] = grid.index(cur);
                q.push(nb);
            }
        }
    }

    buildPath(grid, parent, start, goal, result);
    result.microseconds =
        std::chrono::duration<double, std::micro>(Clock::now() - t0).count();
    return result;
}

SearchResult dijkstra(const Grid& grid, Point start, Point goal) {
    return bestFirst(grid, start, goal, "Dijkstra", [](Point) { return 0; });
}

SearchResult aStar(const Grid& grid, Point start, Point goal) {
    return bestFirst(grid, start, goal, "A*", [goal](Point p) { return manhattan(p, goal); });
}
