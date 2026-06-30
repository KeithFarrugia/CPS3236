#ifndef SPATIAL_GRID_H
#define SPATIAL_GRID_H

#include <unordered_map>
#include <vector>
#include <cmath>
#include "boids.h" // Assume you have a Boid class defined elsewhere

class SpatialGrid {
private:
    struct GridCell {
        std::vector<Boid*> boids;
    };

    std::unordered_map<int, GridCell> grid;
    float cell_size;

    int getCellIndex(float x, float y) const;  // Compute unique cell index
    std::vector<int> getNeighbouringCells(float x, float y) const;  // Get neighboring cells

public:
    SpatialGrid(float vision_radius);
    void clear();  // Clear the grid
    void addBoid(Boid& boid);  // Add a boid to the grid
    void assignBoids(const std::vector<Boid>& boids);  // Assign all boids to the grid
    std::vector<Boid*> findNeighbours(const Boid& boid, float vision_radius) const;  // Find neighbors
    void resetGrid();  // Reset the grid
};

#endif // SPATIAL_GRID_H
