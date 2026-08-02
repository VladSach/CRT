#ifndef CRT_TRIANGLE_H
#define CRT_TRIANGLE_H

#include "Vertex.h"

namespace crt {

struct Triangle {
    Vertex verts[3];
    vec3f normal;

    constexpr Triangle (const vec3f &v0, const vec3f &v1, const vec3f &v2)
        : verts{ v0, v1, v2 }
    {
        normal = normalize(cross(v1 - v0, v2 - v0));
    }

    constexpr vec3f V0() const { return verts[0].pos; }
    constexpr vec3f V1() const { return verts[1].pos; }
    constexpr vec3f V2() const { return verts[2].pos; }
};

} // crt

#endif // CRT_TRIANGLE_H
