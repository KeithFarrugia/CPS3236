import random
import math

def generate_boid_data(num_boids, base_position_range, velocity_range, filename):
    """
    Generates boid data and writes it to a file.
    
    :param num_boids: Number of boids to generate.
    :param base_position_range: Base range (min, max) for x and y positions.
    :param velocity_range: Tuple indicating the range (min, max) for x and y velocities.
    :param filename: Name of the file to write the boid data.
    """
    # Scale the position range based on the square root of the number of boids
    scale_factor = math.sqrt(num_boids / 64)  # Scale relative to the smallest dataset (64 boids)
    scaled_position_range = (base_position_range[0] * scale_factor, base_position_range[1] * scale_factor)
    
    with open(filename, 'w') as f:
        for _ in range(num_boids):
            # Random position (x, y) using the scaled range
            x = random.uniform(*scaled_position_range)
            y = random.uniform(*scaled_position_range)
            
            # Random velocity (vx, vy)
            vx = random.uniform(*velocity_range)
            vy = random.uniform(*velocity_range)
            
            # Write boid data to the file
            f.write(f"{x:.3f}, {y:.3f}, {vx:.3f}, {vy:.3f}\n")
            
    print(f"Generated {num_boids} boids in file: {filename} with position range {scaled_position_range}")

def main():
    # Base position range for 64 boids
    base_position_range = (-100.0, 100.0)   # This will scale as the number of boids increases
    velocity_range = (-2.0, 2.0)            # Range for (vx, vy) velocities
    
    # Generate boid data for different sizes
    sizes = [64, 1024, 4096, 16384]
    for size in sizes:
        filename = f"boids_{size}.txt"
        generate_boid_data(size, base_position_range, velocity_range, filename)

if __name__ == "__main__":
    main()