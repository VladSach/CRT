#ifndef CRT_RAY_H
#define CRT_RAY_H

#include "math/crtmath.h"

namespace crt {

struct Ray {
    vec3f origin;
    vec3f dir;

    constexpr Ray () {}
    constexpr Ray (const vec3f &origin, const vec3f &direction)
        : origin(origin), dir(direction) {}

    // ray parametric equation
    constexpr vec3f at(f32 t) const { return origin + t * dir; }
};

} // crt

#endif // CRT_RAY_H
