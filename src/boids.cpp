#include "boids.h"
#include <algorithm>

config_t Boid::config;
/* ============================================================================
 * ---------------------------- Boid
 * Default constructor initializing position and velocity to zero.
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
Boid::Boid() : pos(0, 0), vel(0, 0) {}

/* ============================================================================
 * ---------------------------- Boid
 * Constructor initializing position and velocity with specified values.
 *
 * ------ Parameters ------
 * x, y: Initial position of the boid.
 * vx, vy: Initial velocity of the boid.
 * ============================================================================ 
 */
Boid::Boid(float x, float y, float vx, float vy) :
    pos(x, y), vel(vx, vy), acc(0, 0) {}

/* ============================================================================
 * ---------------------------- Boid (Copy Constructor)
 * Copies the attributes of another Boid.
 *
 * ------ Parameters ------
 * other: The Boid object to copy.
 * ============================================================================ 
 */
Boid::Boid(const Boid& other) {
    copy(other);
}

/* ============================================================================
 * ---------------------------- operator=
 * Assigns the attributes of another Boid.
 *
 * ------ Parameters ------
 * other: The Boid object to assign.
 * ============================================================================ 
 */
Boid& Boid::operator=(const Boid& other) {
    if (this != &other) {
        copy(other);
    }
    return *this;
}

/* ============================================================================
 * ---------------------------- copy
 * Helper function to copy attributes from another Boid.
 *
 * ------ Parameters ------
 * other: The Boid object to copy.
 * ============================================================================ 
 */
void Boid::copy(const Boid& other) {
    pos = other.pos;
    vel = other.vel;
    acc = other.acc;
}

/* ============================================================================
 * ---------------------------- force_apply
 * Applies a force to the Boid by modifying its acceleration.
 *
 * ------ Parameters ------
 * force: The force vector to apply.
 * ============================================================================ 
 */
void Boid::force_apply(const vec2 force) {
    acc = acc + force;
}

/* ============================================================================
 * ---------------------------- update
 * Updates the Boid's position and velocity based on its acceleration.
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
void Boid::update() {
    vel = vel + acc * config.delta_time;

    if (vel.magnitude() > config.max_speed) {
        vel = vel.normalise() * config.max_speed;
    }

    pos = pos + vel * config.delta_time;
    acc = vec2(0, 0);
}

/* ============================================================================
 * ---------------------------- display
 * Outputs the Boid's position to the console.
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
void Boid::display() const {
    std::cout << "Boid at position " << pos.to_string() << "\n";
}

/* ============================================================================
 * ---------------------------- separation
 * Calculates the separation steering force for the Boid.
 *
 * ------ Parameters ------
 * boids: A vector of nearby boids to consider.
 * ============================================================================ 
 */
vec2 Boid::separation(const std::vector<Boid*> boids) {
    vec2 steer(0, 0);
    int count = 0;

    for (size_t i = 0; i < boids.size(); ++i) {
        float d = (pos - boids[i]->pos).magnitude();
        if (d > 0 && d < config.separation_rad) {
            vec2 diff = pos - boids[i]->pos;
            steer = steer + diff / (diff.dot(diff));
            count++;
        }
    }

    if (count > 0) {
        steer = steer / static_cast<float>(count);
    }

    if (steer.magnitude() > 0) {
        steer = steer.normalise() * config.max_speed - vel;
        if (steer.magnitude() > config.max_force) {
            steer = steer.normalise() * config.max_force;
        }
    }
    return steer;
}

/* ============================================================================
 * ---------------------------- alignment
 * Calculates the alignment steering force for the Boid.
 *
 * ------ Parameters ------
 * boids: A vector of nearby boids to consider.
 * ============================================================================ 
 */
vec2 Boid::alignment(const std::vector<Boid*> boids) {
    vec2 sum(0, 0);
    int count = 0;

    for (size_t i = 0; i < boids.size(); ++i) {
        float d = (pos - boids[i]->pos).magnitude();
        if (d > 0 && d < config.vision_rad) {
            sum = sum + boids[i]->vel;
            count++;
        }
    }

    if (count > 0) {
        sum = sum / static_cast<float>(count);
        sum = sum.normalise() * config.max_speed;

        vec2 steer = sum - vel;

        if (steer.magnitude() > config.max_force) {
            steer = steer.normalise() * config.max_force;
        }

        return steer;
    }
    return vec2(0, 0);
}

/* ============================================================================
 * ---------------------------- cohesion
 * Calculates the cohesion steering force for the Boid.
 *
 * ------ Parameters ------
 * boids: A vector of nearby boids to consider.
 * ============================================================================ 
 */
vec2 Boid::cohesion(const std::vector<Boid*> boids) {
    vec2 sum(0, 0);
    int count = 0;

    for (size_t i = 0; i < boids.size(); ++i) {
        float d = (pos - boids[i]->pos).magnitude();

        if (d > 0 && d < config.vision_rad) {
            sum = sum + boids[i]->pos;
            count++;
        }
    }

    if (count > 0) {
        sum = sum / static_cast<float>(count);
        sum = (sum - pos).normalise() * config.max_speed;

        vec2 steer = sum - vel;

        if (steer.magnitude() > config.max_force) {
            steer = steer.normalise() * config.max_force;
        }

        return steer;
    }
    return vec2(0, 0);
}
