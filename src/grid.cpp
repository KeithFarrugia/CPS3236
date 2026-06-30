#include "grid.h"

/* ============================================================================
 * ---------------------------- SpatialGrid Constructor
 * Initializes the spatial grid with the given vision radius.
 *
 * ------ Parameters ------
 * vision_radius: The radius of vision that determines the size of each grid cell.
 * ============================================================================ 
 */
SpatialGrid::SpatialGrid(float vision_radius) : cell_size(vision_radius + 1) {}

/* ============================================================================
 * ---------------------------- clear
 * Clears the spatial grid by removing all boids.
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
void SpatialGrid::clear() {
    grid.clear();
}

/* ============================================================================
 * ---------------------------- addBoid
 * Adds a boid to the appropriate grid cell based on its position.
 *
 * ------ Parameters ------
 * boid: The boid to be added to the grid.
 * ============================================================================ 
 */
void SpatialGrid::addBoid(Boid& boid) {
    int cell_index = getCellIndex(boid.pos.x, boid.pos.y);
    grid[cell_index].boids.push_back(&boid);
}

/* ============================================================================
 * ---------------------------- assignBoids
 * Assigns a collection of boids to their respective grid cells.
 *
 * ------ Parameters ------
 * boids: A vector of boids to be added to the grid.
 * ============================================================================ 
 */
void SpatialGrid::assignBoids(const std::vector<Boid>& boids) {
    clear();
    for (const Boid& boid : boids) {
        addBoid(const_cast<Boid&>(boid));
    }
}

/* ============================================================================
 * ---------------------------- findNeighbours
 * Finds all boids within the vision radius of the given boid.
 *
 * ------ Parameters ------
 * boid          : The boid for which neighbors are being searched.
 * vision_radius : The radius within which boids are considered neighbors.
 *
 * ------ Returns ------
 * A vector of pointers to neighboring boids.
 * ============================================================================ 
 */
std::vector<Boid*> SpatialGrid::findNeighbours(const Boid& boid, float vision_radius) const {
    std::vector<int> neighbouring_cells = getNeighbouringCells(boid.pos.x, boid.pos.y);

    std::vector<Boid*> neighbours;
    for (int neighbour_cell : neighbouring_cells) {
        if (grid.find(neighbour_cell) != grid.end()) {
            for (Boid* neighbour : grid.at(neighbour_cell).boids) {
                float distance = (boid.pos - neighbour->pos).magnitude();
                if (distance > 0 && distance < vision_radius) {
                    neighbours.push_back(neighbour);
                }
            }
        }
    }
    return neighbours;
}

/* ============================================================================
 * ---------------------------- resetGrid
 * Clears the grid and resets any internal state if necessary.
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
void SpatialGrid::resetGrid() {
    grid.clear();
}

/* ============================================================================
 * ---------------------------- getCellIndex
 * Computes a unique index for a grid cell based on the x and y coordinates.
 *
 * ------ Parameters ------
 * x: The x-coordinate of the position.
 * y: The y-coordinate of the position.
 *
 * ------ Returns ------
 * A unique integer index representing the grid cell.
 * ============================================================================ 
 */
int SpatialGrid::getCellIndex(float x, float y) const {
    int cell_x = static_cast<int>(std::floor(x / cell_size));
    int cell_y = static_cast<int>(std::floor(y / cell_size));
    return (cell_y << 16) ^ cell_x;  // Combine x and y uniquely using bitwise operations
}

/* ============================================================================
 * ---------------------------- getNeighbouringCells
 * Computes the indices of all neighboring grid cells for a given position.
 *
 * ------ Parameters ------
 * x: The x-coordinate of the position.
 * y: The y-coordinate of the position.
 *
 * ------ Returns ------
 * A vector of unique integer indices for neighboring cells.
 * ============================================================================ 
 */
std::vector<int> SpatialGrid::getNeighbouringCells(float x, float y) const {
    int cell_x = static_cast<int>(std::floor(x / cell_size));
    int cell_y = static_cast<int>(std::floor(y / cell_size));

    std::vector<int> neighbours;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            int nx = cell_x + dx;
            int ny = cell_y + dy;
            neighbours.push_back((ny << 16) ^ nx);
        }
    }
    return neighbours;
}
