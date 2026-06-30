#ifndef BOIDS_SIMULATOR_H
#define BOIDS_SIMULATOR_H

#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <mpi.h>
#include <cstring>
#include "boids.h"
#include "grid.h"
#include <sstream>
#include <dirent.h>
#include <sys/types.h>
#include <unistd.h>
#include <iostream>
#include <sys/stat.h>
#include <sys/types.h>

class Boids_Simulator {
public:
    int     world_size;
    int     world_rank;
    
    Boids_Simulator(
        config_t    config              , std::string   output_dir, 
        std::string input_file = ""     , bool          use_file_input = false, 
        bool        enable_output = true
    );

    void init();
    void run();

private:
    int     curr_boids_size;
    int     local_boids_size;
    
    bool    enable_output;
    bool    use_file_input;
    bool    is_initialised;

    Boid*   curr_boids;
    Boid*   local_boids;

    config_t            config;
    std::string         output_dir;
    std::string         input_file;
    SpatialGrid         grid;

    void run_frame              (int step);
    void save_frame             (int frameNumber);
    void clear_output_dir       ();
    void load_boids_from_file   ();
    void generate_random_boids  ();
};

#endif //BOIDS_SIMULATOR_H