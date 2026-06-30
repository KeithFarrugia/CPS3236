#include "boids_simulator.h"

/* ============================================================================
 * ---------------------------- Boids_Simulator
 * Constructor to initialize the Boids_Simulator with given configurations.
 *
 * ------ Parameters ------
 * config: Simulation configuration.
 * output_dir: Directory to save simulation output.
 * input_file: Input file containing boids data.
 * use_file_input: Flag to enable input from file.
 * enable_output: Flag to enable saving simulation frames.
 * ============================================================================ 
 */
Boids_Simulator::Boids_Simulator(
    config_t    config          , std::string   output_dir      , 
    std::string input_file      , bool          use_file_input  , 
    bool        enable_output
) :
    config          (config             ), output_dir       (output_dir     ), 
    input_file      (input_file         ), use_file_input   (use_file_input ), 
    is_initialised  (false              ), enable_output    (enable_output  ),
    
    grid            (std::max(config.vision_rad, config.separation_rad) )
{}

/* ============================================================================
 * ---------------------------- clear_output_dir
 * Clears all files in the output directory or creates it if it does not exist.
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
void Boids_Simulator::clear_output_dir() {
    DIR *dir = opendir(output_dir.c_str());

    // ---------------------------- Directory Exits - clear it
    if (dir) {
        struct dirent *entry;
        while ((entry = readdir(dir)) != NULL) {
            if (strcmp(entry->d_name, "." ) != 0 && 
                strcmp(entry->d_name, "..") != 0
            ){
                std::string path = output_dir + "/" + entry->d_name;
                std::remove(path.c_str());
            }
        }
        closedir(dir);

    // ---------------------------- Directory Does NOT Exits - create it
    } else {
        mkdir(output_dir.c_str(), 0777);
    }
}

/* ============================================================================
 * ---------------------------- save_frame
 * Saves the current state of the boids to a file for the given frame.
 *
 * ------ Parameters ------
 * frameNumber: The current frame number to save.
 * ============================================================================ 
 */
void Boids_Simulator::save_frame(int frameNumber) {
    std::string     filename =  output_dir  + 
                                "boids_"    + 
                                std::to_string(frameNumber) + 
                                ".txt";
    std::ofstream   outFile(filename);

    if (!outFile.is_open()) {
        std::cerr 
            << "Error: Could not open file " 
            << filename 
            << " for writing." 
            << std::endl;
        return;
    }

    for (int i = 0; i < config.boid_count; i++) {
        outFile << std::fixed << std::setprecision(2)
                << curr_boids[i].pos.x << ", " << curr_boids[i].pos.y << ", "
                << curr_boids[i].vel.x << ", " << curr_boids[i].vel.y << "\n";
    }

    outFile.close();
}

/* ============================================================================
 * ---------------------------- load_boids_from_file
 * Loads boids data from an input file, initializing all necessary buffers.
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
void Boids_Simulator::load_boids_from_file() {
    std::ifstream inFile(input_file);
    if (!inFile.is_open()) {
        std::cerr 
            << "Error: Could not open file "
            << input_file 
            << " for reading." 
            << std::endl;
        return;
    }
    
    std::vector<Boid> temp_boids;
    temp_boids.clear();

    std::string line;
    while (std::getline(inFile, line)) {
        std::stringstream ss(line);
        float x, y, vx, vy;
        char comma;

        if (ss >> x >> comma >> y >> comma >> vx >> comma >> vy) {
            temp_boids.emplace_back(x, y, vx, vy);
        }
    }

    config.boid_count     = temp_boids.size();

    // ---------------------------------- Padding
    curr_boids_size  = 
        ((config.boid_count + world_size - 1) / world_size) * world_size;
    local_boids_size =   curr_boids_size   / world_size;
    
    curr_boids  = (Boid*)malloc(curr_boids_size  * sizeof(Boid));
    local_boids = (Boid*)malloc(local_boids_size * sizeof(Boid));

    int actual_boid_count = config.boid_count;
    Boid::config          = config;

    // ---------------------------------- Transfer Data
    for(int i = 0; i < actual_boid_count; i++){
        curr_boids[i]                   = temp_boids[i];
        curr_boids[i].config.boid_count = actual_boid_count;
        grid.addBoid(curr_boids[i]);
    }

    // ---------------------------------- Add default Data to padding boids
    for(int i = actual_boid_count; i < curr_boids_size; i++){
        curr_boids[i] = Boid();
    }
    

    // ---------------------------------- Add default Data to local boids list
    for(int i = 0; i < local_boids_size; i++){
        local_boids[i] = Boid();
    }
    // ---------------------------------- Padding
    inFile.close();
}

/* ============================================================================
 * ---------------------------- generate_random_boids
 * Generates boids with random positions and velocities for the simulation.
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
void Boids_Simulator::generate_random_boids() {
    curr_boids_size  = ((config.boid_count + world_size - 1) / world_size) * world_size;
    local_boids_size =   curr_boids_size   / world_size;
    
    curr_boids  = (Boid*)malloc(curr_boids_size  * sizeof(Boid));
    local_boids = (Boid*)malloc(local_boids_size * sizeof(Boid));

    int actual_boid_count = config.boid_count;
    
    for(int i = 0; i < actual_boid_count; i++){
        curr_boids[i] = Boid(
            static_cast<float>(rand() % 600 - 300),
            static_cast<float>(rand() % 600 - 300),
            static_cast<float>(rand() %   4 -   2), 
            static_cast<float>(rand() %   4 -   2)
        );
    }

    for(int i = actual_boid_count; i < curr_boids_size; i++){
        curr_boids[i] = Boid();
    }
    

    for(int i = 0; i < local_boids_size; i++){
        local_boids[i] = Boid();
    }
}
