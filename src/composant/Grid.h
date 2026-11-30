#ifndef GRID_H
#define GRID_H

#include <memory>
#include <vector>
#include "Cell.h"
#include "Topology.h"
#include "Pattern.h"

class Grid {
public:
    Grid(int rows, int cols, std::unique_ptr<Topology> topology = nullptr);

    Grid(const Grid& other);
    Grid& operator=(const Grid& other);
    Grid(Grid&&) noexcept = default;
    Grid& operator=(Grid&&) noexcept = default;
    ~Grid() = default;

    int getRows() const;
    int getCols() const;

    Cell& getCell(int row, int col);
    const Cell& getCell(int row, int col) const;

    int countAliveNeighbours(int row, int col) const;

    void placePattern(const Pattern& pattern, int row, int col);

    bool operator==(const Grid& other) const;
    bool operator!=(const Grid& other) const;

private:
    int rows;
    int cols;
    std::vector<Cell> cells;            
    std::unique_ptr<Topology> topology;

    std::size_t index(int row, int col) const;   
};

#endif 
