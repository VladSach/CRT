#ifndef CRT_RAY_H
#define CRT_RAY_H

#include "math/crtmath.h"
#include "Triangle.h"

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

// FIX: I don't like it here, but also don't now where to put it elsewhere
inline b8 test_intersect(const Ray &ray, const Triangle &tri, f32 &out)
{
    constexpr f32 epsilon = 1e-8f;

    f32 proj = dot(tri.normal, ray.dir);
    f32 dist = dot(tri.V0() - ray.origin, tri.normal);

    if (abs(proj) < epsilon) { return false; }

    f32 t = dist / proj;
    if (t < epsilon) { return false; }

    vec3f p = ray.at(t);

    vec3f v0p = p - tri.V0();
    vec3f v1p = p - tri.V1();
    vec3f v2p = p - tri.V2();

    vec3f e0 = tri.V1() - tri.V0();
    vec3f e1 = tri.V2() - tri.V1();
    vec3f e2 = tri.V0() - tri.V2();

    if (dot(tri.normal, cross(e0, v0p)) < .0f) { return false; }
    if (dot(tri.normal, cross(e1, v1p)) < .0f) { return false; }
    if (dot(tri.normal, cross(e2, v2p)) < .0f) { return false; }

    out = t;

    return true;
}

} // crt

#endif // CRT_RAY_H
