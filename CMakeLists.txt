cmake_minimum_required(VERSION 3.5.0)
project(Boids VERSION 0.1.0 LANGUAGES C CXX)

find_package(MPI REQUIRED)
set(CMAKE_CXX_COMPILER mpicxx)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
    Boids
    main.cpp
    src/grid.cpp
    src/vec2.cpp
    src/boids.cpp
    src/boids_simulator.cpp
    src/boids_simulator_mpi.cpp
)

find_package(OpenMP REQUIRED)
if(OpenMP_CXX_FOUND)
    target_link_libraries(Boids PRIVATE OpenMP::OpenMP_CXX)
endif()

target_include_directories(Boids PRIVATE ${MPI_INCLUDE_PATH})
target_link_libraries(Boids PRIVATE ${MPI_CXX_LIBRARIES})