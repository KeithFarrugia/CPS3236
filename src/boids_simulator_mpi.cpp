#include "boids_simulator.h"

/* ============================================================================
 * ---------------------------- init
 * Initializes the MPI environment, sets up the simulation, and ensures
 * prerequisites for running the Boids simulation are met. Loads boids 
 * either from a file or generates them randomly.
 *
 * ------ Details ------
 * - Initializes MPI and assigns rank and size to processors.
 * - Clears output directory for fresh simulation results.
 * - Loads boids data either from file or generates random boids if no input
 *   file is specified.
 * - Ensures the number of boids is sufficient for the available processors.
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
void Boids_Simulator::init() {
    int rc = MPI_Init(NULL, NULL);
    if (rc != MPI_SUCCESS) {
        printf ("Error starting MPI program. Terminating.\n");
        MPI_Abort(MPI_COMM_WORLD, rc);
    }
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &world_rank);
    

    clear_output_dir();
    
    if (use_file_input && !input_file.empty()) {
        load_boids_from_file();
    } else {
        generate_random_boids();
    }

    
    if (config.boid_count < world_size) {
        if (world_rank == 0) {
            printf("Array length is less then the number of processors.\n");
        }
        exit(EXIT_FAILURE);
    }

    


    is_initialised = true;
}



/* ============================================================================
 * ---------------------------- run_frame
 * Simulates a single frame in the Boids simulation, updating the local boids 
 * based on separation, alignment, and cohesion forces. Synchronizes updated 
 * boids data across all processors.
 *
 * ------ Details ------
 * - Divides boids among processors based on rank.
 * - Each processor calculates forces and updates its boids locally.
 * - Updates the spatial grid and synchronizes the boid positions across
 *   all processors using MPI_Allgather.
 * - Optionally saves the frame data if output is enabled and rank is 0.
 *
 * ------ Parameters ------
 * step: The current frame step in the simulation.
 * ============================================================================ 
 */
void Boids_Simulator::run_frame(int step){
    int start_index =  world_rank      * local_boids_size    ;
    int end_index   = (world_rank + 1) * local_boids_size - 1;

    if (end_index  >= config.boid_count ) {
        end_index   = config.boid_count - 1;
    }
    
    #pragma omp parallel for
    for (int i = 0; i < local_boids_size; ++i) {
        local_boids[i] = curr_boids[start_index+i];
        std::vector<Boid*> neighbours = grid.findNeighbours(curr_boids[start_index+i], config.vision_rad);
        
        vec2 sep = curr_boids[start_index+i].separation(neighbours);
        vec2 ali = curr_boids[start_index+i].alignment (neighbours);
        vec2 coh = curr_boids[start_index+i].cohesion  (neighbours);

        local_boids[i].force_apply(sep * config.separation);
        local_boids[i].force_apply(ali * config.alignment );
        local_boids[i].force_apply(coh * config.cohesion  );

        local_boids[i].update();
    }

    #pragma omp single
    {
        grid.clear();

        MPI_Allgather(
            local_boids, local_boids_size * sizeof(Boid), MPI_BYTE, 
            curr_boids , local_boids_size * sizeof(Boid), MPI_BYTE,
            MPI_COMM_WORLD
        );

        for(int i = 0; i < config.boid_count; i++){
            grid.addBoid(curr_boids[i]);
        }

        if(enable_output == true && world_rank == 0){
            save_frame(step);
        }
    }
}





void Boids_Simulator::run() {

    if (!is_initialised) {
        throw std::runtime_error("Simulation not initialised!");
    }

    for (int step = 0; step < config.frames; ++step) {
        run_frame(step);
    }
    printf ("Number of MPI tasks: %d, My rank: %d\n", world_size,world_rank);
    MPI_Finalize();
}