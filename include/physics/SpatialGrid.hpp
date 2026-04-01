#pragma once
#include "math/Vec3.hpp"
#include <vector>
#include <cmath>
#include <algorithm>

namespace materia {

class SpatialGrid {
public:
    int cols, rows;
    float cellSize;
    // Cada celda es una lista de los índices de las partículas que contiene
    std::vector<std::vector<int>> cells;

    SpatialGrid(int width, int height, float cellSize) {
        this->cellSize = cellSize;
        cols = std::ceil(width / cellSize);
        rows = std::ceil(height / cellSize);
        cells.resize(cols * rows);
    }

    void clear() {
        for (auto& cell : cells) {
            cell.clear();
        }
    }

    int getCellIndex(float x, float y) {
        int cx = std::max(0, std::min((int)(x / cellSize), cols - 1));
        int cy = std::max(0, std::min((int)(y / cellSize), rows - 1));
        return cy * cols + cx;
    }

    void insert(int particleIndex, const Vec3& pos) {
        cells[getCellIndex(pos.x, pos.y)].push_back(particleIndex);
    }

    // Devuelve los índices de las celdas vecinas (incluyendo la propia)
    std::vector<int> getNeighborCells(float x, float y) {
        std::vector<int> neighborCells;
        int cx = (int)(x / cellSize);
        int cy = (int)(y / cellSize);

        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                int nx = cx + i;
                int ny = cy + j;
                if (nx >= 0 && nx < cols && ny >= 0 && ny < rows) {
                    neighborCells.push_back(ny * cols + nx);
                }
            }
        }
        return neighborCells;
    }
};

} // namespace materia