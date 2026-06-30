#include "vec2.h"
#include <iostream>
#include <cmath>
#include <stdexcept>

/* ============================================================================
 * ---------------------------- vec2 Constructor
 * Initializes a 2D vector with the provided x and y values. Defaults to (0, 0).
 *
 * ------ Parameters ------
 * x: The x-coordinate of the vector (default is 0.0).
 * y: The y-coordinate of the vector (default is 0.0).
 * ============================================================================ 
 */
vec2::vec2(float x, float y) : x(x), y(y) {}

/* ============================================================================
 * ---------------------------- magnitude
 * Calculates and returns the magnitude (length) of the vector.
 *
 * ------ Returns ------
 * A float representing the magnitude of the vector.
 * ============================================================================ 
 */
float vec2::magnitude() const {
    return std::sqrt(x * x + y * y);
}

/* ============================================================================
 * ---------------------------- normalise
 * Returns a normalized version of the vector (unit vector).
 * If the magnitude is 0, returns a zero vector.
 *
 * ------ Returns ------
 * A vec2 object representing the normalized vector.
 * ============================================================================ 
 */
vec2 vec2::normalise() const {
    float mag = magnitude();
    return (mag > 0) ? (*this / mag) : vec2(0, 0);
}

/* ============================================================================
 * ---------------------------- dot
 * Calculates the dot product of the current vector with another vector.
 *
 * ------ Parameters ------
 * other: The other vec2 object to compute the dot product with.
 *
 * ------ Returns ------
 * A float representing the dot product of the two vectors.
 * ============================================================================ 
 */
float vec2::dot(const vec2& other) const {
    return x * other.x + y * other.y;
}

/* ============================================================================
 * ---------------------------- cross
 * Calculates the 2D cross product (determinant) of the current vector
 * with another vector.
 *
 * ------ Parameters ------
 * other: The other vec2 object to compute the cross product with.
 *
 * ------ Returns ------
 * A float representing the 2D cross product.
 * ============================================================================ 
 */
float vec2::cross(const vec2& other) const {
    return x * other.y - y * other.x;
}

/* ============================================================================
 * ---------------------------- operator+
 * Adds the current vector with another vector and returns the result.
 *
 * ------ Parameters ------
 * other: The other vec2 object to add.
 *
 * ------ Returns ------
 * A vec2 object representing the result of the addition.
 * ============================================================================ 
 */
vec2 vec2::operator+(const vec2& other) const {
    return vec2(x + other.x, y + other.y);
}

/* ============================================================================
 * ---------------------------- operator-
 * Subtracts another vector from the current vector and returns the result.
 *
 * ------ Parameters ------
 * other: The other vec2 object to subtract.
 *
 * ------ Returns ------
 * A vec2 object representing the result of the subtraction.
 * ============================================================================ 
 */
vec2 vec2::operator-(const vec2& other) const {
    return vec2(x - other.x, y - other.y);
}

/* ============================================================================
 * ---------------------------- operator*
 * Multiplies the current vector by a scalar and returns the result.
 *
 * ------ Parameters ------
 * scalar: The scalar value to multiply the vector by.
 *
 * ------ Returns ------
 * A vec2 object representing the scaled vector.
 * ============================================================================ 
 */
vec2 vec2::operator*(float scalar) const {
    return vec2(x * scalar, y * scalar);
}

/* ============================================================================
 * ---------------------------- operator/
 * Divides the current vector by a scalar and returns the result.
 * Throws an exception if the scalar is zero.
 *
 * ------ Parameters ------
 * scalar: The scalar value to divide the vector by.
 *
 * ------ Returns ------
 * A vec2 object representing the scaled vector.
 *
 * ------ Throws ------
 * std::runtime_error: If the scalar is 0.
 * ============================================================================ 
 */
vec2 vec2::operator/(float scalar) const {
    if (scalar == 0) {
        throw std::runtime_error("Division by zero.");
    }
    return vec2(x / scalar, y / scalar);
}

/* ============================================================================
 * ---------------------------- operator=
 * Assigns the values of another vector to the current vector.
 *
 * ------ Parameters ------
 * other: The other vec2 object to copy from.
 *
 * ------ Returns ------
 * A reference to the current vec2 object.
 * ============================================================================ 
 */
vec2& vec2::operator=(const vec2& other) {
    if (this == &other) {
        return *this;
    }
    x = other.x;
    y = other.y;
    return *this;
}

/* ============================================================================
 * ---------------------------- operator==
 * Compares the current vector with another vector for equality.
 *
 * ------ Parameters ------
 * other: The other vec2 object to compare with.
 *
 * ------ Returns ------
 * True if the vectors are equal, otherwise false.
 * ============================================================================ 
 */
bool vec2::operator==(const vec2& other) const {
    return x == other.x && y == other.y;
}

/* ============================================================================
 * ---------------------------- operator!=
 * Compares the current vector with another vector for inequality.
 *
 * ------ Parameters ------
 * other: The other vec2 object to compare with.
 *
 * ------ Returns ------
 * True if the vectors are not equal, otherwise false.
 * ============================================================================ 
 */
bool vec2::operator!=(const vec2& other) const {
    return !(*this == other);
}

/* ============================================================================
 * ---------------------------- to_string
 * Converts the vector to a string in the format "<x, y>".
 *
 * ------ Returns ------
 * A string representation of the vector.
 * ============================================================================ 
 */
std::string vec2::to_string() const {
    return "<" + std::to_string(x) + "," + std::to_string(y) + ">";
}

/* ============================================================================
 * ---------------------------- print
 * Prints the vector to the console in the format "(x, y)".
 *
 * ------ Parameters ------
 * None.
 * ============================================================================ 
 */
void vec2::print() const {
    std::cout << "(" << x << ", " << y << ")" << std::endl;
}
