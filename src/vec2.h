#ifndef VEC2_H
#define VEC2_H

#include <string>

struct vec2 {
    float x, y;
    vec2(float x = 0.0, float y = 0.0);

    float   magnitude   () const;
    vec2    normalise   () const;

    float   dot         (const vec2&    other) const;
    float   cross       (const vec2&    other) const;

    vec2    operator+   (const vec2&    other ) const;
    vec2    operator-   (const vec2&    other ) const;
    vec2    operator*   (float          scalar) const;
    vec2    operator/   (float          scalar) const;
    vec2&   operator=   (const vec2&    other );
    bool    operator==  (const vec2&    other ) const;
    bool    operator!=  (const vec2&    other ) const;

    std::string to_string() const;
    void print() const;
};

#endif // VEC2_H
