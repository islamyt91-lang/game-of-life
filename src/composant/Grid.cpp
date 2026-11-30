#include "Grid.h"
#include "AliveState.h"
#include "BoundedTopology.h"
#include <stdexcept>
#include <string>

Grid::Grid(int r, int c, std::unique_ptr<Topology> topo)
    : rows(r), cols(c), topology(std::move(topo)) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Grid : dimensions invalides (" +
                                    std::to_string(rows) + "x" + std::to_string(cols) + ")");
    }
    if (!topology) {
        topology = std::make_unique<BoundedTopology>();
    }
    cells.resize(static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols));
}

Grid::Grid(const Grid& other)
    : rows(other.rows), cols(other.cols), cells(other.cells),
      topology(other.topology->clone()) {}

Grid& Grid::operator=(const Grid& other) {
    if (this != &other) {
        rows = other.rows;
        cols = other.cols;
        cells = other.cells;
        topology = other.topology->clone();
    }
    return *this;
}

int Grid::getRows() const {
    return rows;
}

int Grid::getCols() const {
    return cols;
}

std::size_t Grid::index(int row, int col) const {
    if (row < 0 || row >= rows || col < 0 || col >= cols) {
        throw std::out_of_range("Grid : case (" + std::to_string(row) + ", " +
                                std::to_string(col) + ") hors de la grille");
    }
    return static_cast<std::size_t>(row) * static_cast<std::size_t>(cols) +
           static_cast<std::size_t>(col);
}

Cell& Grid::getCell(int row, int col) {
    return cells[index(row, col)];
}

const Cell& Grid::getCell(int row, int col) const {
    return cells[index(row, col)];
}

int Grid::countAliveNeighbours(int row, int col) const {
    int count = 0;
    for (const Position& p : topology->neighbours(row, col, rows, cols)) {
        if (cells[index(p.row, p.col)].isAlive()) {
            ++count;
        }
    }
    return count;
}

void Grid::placePattern(const Pattern& pattern, int row, int col) {
    for (const Position& p : pattern.getCells()) {
        const int r = row + p.row;
        const int c = col + p.col;
        if (r < 0 || r >= rows || c < 0 || c >= cols) continue;
        Cell& cell = cells[index(r, c)];
        if (!cell.isObstacle()) {
            cell.setState(AliveState::instance());
        }
    }
}

bool Grid::operator==(const Grid& other) const {
    if (rows != other.rows || cols != other.cols) return false;
    for (std::size_t i = 0; i < cells.size(); ++i) {
        if (cells[i].isAlive() != other.cells[i].isAlive()) return false;
    }
    return true;
}

bool Grid::operator!=(const Grid& other) const {
    return !(*this == other);
}
