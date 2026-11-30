#include "BoundedTopology.h"

std::vector<Position> BoundedTopology::neighbours(int row, int col, int rows, int cols) const {
    std::vector<Position> result;
    result.reserve(8);
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            if (dr == 0 && dc == 0) continue;
            const int r = row + dr;
            const int c = col + dc;
            if (r >= 0 && r < rows && c >= 0 && c < cols) {
                result.emplace_back(r, c);
            }
        }
    }
    return result;
}

std::unique_ptr<Topology> BoundedTopology::clone() const {
    return std::make_unique<BoundedTopology>(*this);
}
