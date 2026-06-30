#include <iostream>
#include <cstdlib>
#include <getopt.h>
#include <string>

#include "src/boids_simulator.h"
#include <mpi.h>
#include <omp.h>
#include <chrono>

/* ============================================================================
 * ---------------------------- parse_arguments
 * Parses the command-line arguments and updates the configuration parameters.
 *
 * ------ Parameters ------
 * argc          : The number of command-line arguments.
 * argv          : Array of command-line arguments.
 * config        : A reference to the config_t structure that stores simulation parameters.
 * input_file    : Reference to the input file path (if provided).
 * output_dir    : Reference to the output directory path.
 * use_file_input: Boolean flag indicating whether to use file input.
 * enable_output : Boolean flag indicating whether output is enabled.
 * ============================================================================ 
 */
void parse_arguments(int argc, char* argv[], config_t& config, std::string& input_file, std::string& output_dir, 
                     bool& use_file_input, bool& enable_output) {
    int opt;
    
    while ((opt = getopt(argc, argv, "f:o:p:b:s:a:c:m:i:d:")) != -1) {
        switch (opt) {
            case 'f':   input_file                  = optarg;
                        use_file_input              = true;
                        break;
            case 'o':   enable_output               = (std::string(optarg) == "true");
                        break;
            case 'p':   output_dir                  = optarg;
                        break;
            case 'b':   config.boid_count           = std::stoi(optarg);
                        break;
            case 's':   config.separation           = std::stof(optarg);
                        break;
            case 'a':   config.alignment            = std::stof(optarg);
                        break;
            case 'c':   config.cohesion             = std::stof(optarg);
                        break;
            case 'm':   config.max_force            = std::stof(optarg);
                        break;
            case 'i':   config.frames               = std::stoi(optarg);
                        break;
            case 'd':   config.delta_time           = std::stof(optarg);
                        break;

            default:
                std::cerr << "Usage: " << argv[0] << " [options]"                               << std::endl;
                std::cerr << "Options:"                                                         << std::endl;
                std::cerr << "  -f <file>       Input file for boid positions and velocities"   << std::endl;
                std::cerr << "  -o <bool>       Whether or not there should be an output"       << std::endl;
                std::cerr << "  -p <dir>        Output directory (default: ../Output/)"         << std::endl;
                std::cerr << "  -b <count>      Number of boids (default: 256)"                 << std::endl;
                std::cerr << "  -s <factor>     Separation weight (default: 1.5)"               << std::endl;
                std::cerr << "  -a <factor>     Alignment weight (default: 1)"                  << std::endl;
                std::cerr << "  -c <factor>     Cohesion weight (default: 1)"                   << std::endl;
                std::cerr << "  -m <value>      Maximum force (default: 0.1)"                   << std::endl;
                std::cerr << "  -i <iterations> Number of iterations (default: 1000)"           << std::endl;
                std::cerr << "  -d <time_step>  Simulation time step (default: 1)"              << std::endl;
                exit(EXIT_FAILURE);
        }
    }
}

/* ============================================================================
 * ---------------------------- main
 * Main entry point of the simulation program. Parses arguments, initializes the
 * simulator, and runs the boid simulation.
 *
 * ------ Parameters ------
 * argc          : The number of command-line arguments.
 * argv          : Array of command-line arguments.
 * ============================================================================ 
 */
int main(int argc, char* argv[]) {
    omp_set_dynamic(0);
    omp_set_num_threads(4);
    
    srand(static_cast<unsigned int>(time(0)));


    config_t default_config;
    std::string     input_file      = "";
    std::string     output_dir      = "../Simulator Output/";
    bool            use_file_input  = false;
    bool            enable_output   = true;

    parse_arguments(
        argc            , argv      , 
        default_config  , 
        input_file      , output_dir, 
        use_file_input  , enable_output
    );

    Boids_Simulator simulator(
        default_config  , 
        output_dir      , input_file    , 
        use_file_input  , enable_output
    );

    simulator.init();

    auto start_time = std::chrono::high_resolution_clock::now();

    simulator.run();
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);

    std::cout 
        << "\nRank[" 
        << std::to_string(simulator.world_rank) 
        << "]: Simulation completed in " 
        << duration.count() 
        << " ms.\n";

    return 0;
}
