#pragma once

#include <cstdint>
#include <string>
#include <vector>

// Tipos de célula do mapa.
enum class Cell : std::uint8_t { Wall, Floor, Mud };

struct Point {
    int x = 0;
    int y = 0;
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
    bool operator!=(const Point& o) const { return !(*this == o); }
};

// Mapa 2D com paredes, chão (custo 1) e lama (custo maior).
class Grid {
public:
    Grid(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }

    bool inBounds(Point p) const;
    bool walkable(Point p) const;
    int cost(Point p) const;  // custo para ENTRAR na célula

    Cell at(Point p) const { return cells_[index(p)]; }
    void set(Point p, Cell c) { cells_[index(p)] = c; }

    int index(Point p) const { return p.y * width_ + p.x; }
    Point point(int idx) const { return {idx % width_, idx / width_}; }

    // Vizinhos ortogonais que podem ser percorridos.
    std::vector<Point> neighbors(Point p) const;

    static constexpr int kMudCost = 5;

private:
    int width_;
    int height_;
    std::vector<Cell> cells_;
};

// Gera um labirinto usando backtracking recursivo (DFS aleatória),
// depois abre algumas paredes extras para criar caminhos alternativos
// e espalha lama, deixando a comparação entre algoritmos interessante.
Grid generateMaze(int width, int height, unsigned seed);
