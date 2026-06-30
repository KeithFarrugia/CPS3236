#ifndef BOID_H
#define BOID_H

#include <iostream>
#include <string>
#include <vector>

#include "vec2.h"

/* ============================================================================
 * ---------------------------- config_t
 * Holds the configuration parameters for the simulation.
 *
 * ------ Members ------
 * boid_count     : Total number of boids in the simulation.
 * frames         : Number of frames to simulate.
 * alignment      : Weight for the alignment behavior.
 * cohesion       : Weight for the cohesion behavior.
 * separation     : Weight for the separation behavior.
 * max_force      : Maximum force a boid can apply.
 * max_speed      : Maximum speed a boid can achieve.
 * vision_rad     : Radius within which boids perceive neighbors.
 * separation_rad : Radius within which separation is applied.
 * delta_time     : Time step for simulation updates.
 * ============================================================================ 
 */
struct config_t{
    int     boid_count      = 256;
    int     frames          = 1000;
    float   alignment       = 1.0f;
    float   cohesion        = 1.0f;
    float   separation      = 1.5f;
    float   max_force       = 0.1f;
    float   max_speed       = 2.0f;
    float   vision_rad      = 50.0f;
    float   separation_rad  = 25.0f;
    float   delta_time      = 1.0f;

    config_t() = default;
    config_t(const config_t& other) = default;

    config_t& operator=(const config_t& other) = default;

    void display() const {
        std::cout << "Configuration Settings:\n";
        std::cout << "  Boid Count          : " << boid_count       << "\n";
        std::cout << "  Frames              : " << frames           << "\n";
        std::cout << "  Alignment Weight    : " << alignment        << "\n";
        std::cout << "  Cohesion Weight     : " << cohesion         << "\n";
        std::cout << "  Separation Weight   : " << separation       << "\n";
        std::cout << "  Max Force           : " << max_force        << "\n";
        std::cout << "  Max Speed           : " << max_speed        << "\n";
        std::cout << "  Vision Radius       : " << vision_rad       << "\n";
        std::cout << "  Separation Radius   : " << separation_rad   << "\n";
        std::cout << "  Delta Time          : " << delta_time       << "\n";
    }
};







class Boid {
public:
    vec2 pos, vel, acc;
    static config_t config;

    Boid();
    Boid(float x, float y, float vx, float vy);
    Boid(const Boid& other);


    Boid& operator=(const Boid& other);

    void force_apply(const vec2 force);
    void update();
    
    vec2 separation (const std::vector<Boid*> boids);
    vec2 alignment  (const std::vector<Boid*> boids);
    vec2 cohesion   (const std::vector<Boid*> boids);

    void display() const;

private:
    void copy(const Boid& other);
};

#endif //BOID_H