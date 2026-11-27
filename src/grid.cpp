#include "grid.hpp"

#include <algorithm>
#include <random>
#include <stack>

Grid::Grid(int width, int height)
    : width_(width), height_(height), cells_(static_cast<size_t>(width * height), Cell::Wall) {}

bool Grid::inBounds(Point p) const {
    return p.x >= 0 && p.y >= 0 && p.x < width_ && p.y < height_;
}

bool Grid::walkable(Point p) const {
    return inBounds(p) && at(p) != Cell::Wall;
}

int Grid::cost(Point p) const {
    return at(p) == Cell::Mud ? kMudCost : 1;
}

std::vector<Point> Grid::neighbors(Point p) const {
    static const Point dirs[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    std::vector<Point> result;
    result.reserve(4);
    for (const auto& d : dirs) {
        Point n{p.x + d.x, p.y + d.y};
        if (walkable(n)) result.push_back(n);
    }
    return result;
}

Grid generateMaze(int width, int height, unsigned seed) {
    // Dimensões ímpares garantem paredes nas bordas e células nos índices ímpares.
    if (width % 2 == 0) ++width;
    if (height % 2 == 0) ++height;

    Grid grid(width, height);
    std::mt19937 rng(seed);

    // 1) Backtracking recursivo com pilha explícita (evita estouro de pilha).
    std::stack<Point> stack;
    Point start{1, 1};
    grid.set(start, Cell::Floor);
    stack.push(start);

    const Point jumps[] = {{2, 0}, {-2, 0}, {0, 2}, {0, -2}};

    while (!stack.empty()) {
        Point cur = stack.top();
        std::vector<Point> options;
        for (const auto& j : jumps) {
            Point n{cur.x + j.x, cur.y + j.y};
            if (n.x > 0 && n.y > 0 && n.x < width - 1 && n.y < height - 1 &&
                grid.at(n) == Cell::Wall) {
                options.push_back(n);
            }
        }
        if (options.empty()) {
            stack.pop();
            continue;
        }
        Point next = options[rng() % options.size()];
        Point between{(cur.x + next.x) / 2, (cur.y + next.y) / 2};
        grid.set(between, Cell::Floor);
        grid.set(next, Cell::Floor);
        stack.push(next);
    }

    // 2) Remove ~8% das paredes internas para criar ciclos (vários caminhos possíveis).
    std::uniform_real_distribution<double> chance(0.0, 1.0);
    for (int y = 1; y < height - 1; ++y) {
        for (int x = 1; x < width - 1; ++x) {
            Point p{x, y};
            if (grid.at(p) != Cell::Wall) continue;
            bool horizontal = grid.walkable({x - 1, y}) && grid.walkable({x + 1, y});
            bool vertical = grid.walkable({x, y - 1}) && grid.walkable({x, y + 1});
            if ((horizontal || vertical) && chance(rng) < 0.08) grid.set(p, Cell::Floor);
        }
    }

    // 3) Espalha lama em ~15% do chão.
    for (int y = 1; y < height - 1; ++y) {
        for (int x = 1; x < width - 1; ++x) {
            Point p{x, y};
            if (grid.at(p) == Cell::Floor && chance(rng) < 0.15) grid.set(p, Cell::Mud);
        }
    }

    // Início e fim sempre em chão comum.
    grid.set({1, 1}, Cell::Floor);
    grid.set({width - 2, height - 2}, Cell::Floor);
    return grid;
}
