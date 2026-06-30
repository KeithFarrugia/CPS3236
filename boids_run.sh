#!/bin/sh
#
# Your job name
#$ -N BOIDS_DEMO
#
# Use current working directory
#$ -cwd
#
# pe (Parallel environment) request. Set your number of processors here.
# Available: openmpi_2x1, openmpi_4x1, openmpi_6x1, openmpi_12x1
#$ -pe openmpi_4x1 12
#
# Run job through bash shell
#$ -S /bin/bash
 
# If modules are needed, source modules environment:
. /etc/profile.d/modules.sh
 
# Add any modules you might require:
module load openmpi/gcc/64/1.8.8
module load gcc/7.2.0
module load python/3.7.5  # Example of loading the Python module (if needed)
module unload gcc/
# The following output will show in the output file
echo "Got $NSLOTS processors."
echo "4 nodes 2 cores"
# Define number of openmp threads
export OMP_NUM_THREADS=6

# Run the Python script (ensure the path is correct)
mpirun -npernode 4 ./Boids -b 1000 -s 1.5 -a 1.0 -c 1.0 -m 0.1 -i 256 -d 1.0 -f ./input/boids_1024.txt -o true -p ./Output/


qsub boids_run.sh
qsat