#ifndef CRT_VERTEX_H
#define CRT_VERTEX_H

#include "math/vec2f.h"
#include "math/vec3f.h"

namespace crt {

struct Vertex {
    vec3f pos;
    vec3f normal;
    // vec2f tc;

    constexpr Vertex () {}
    constexpr Vertex (const vec3f &v) : pos(v) {}
    constexpr Vertex (f32 a, f32 b, f32 c) : pos({ a, b, c }) {}

    constexpr b8 operator ==(const Vertex &other) const {
        return (
            this->pos == other.pos
        );
    }
};

} // crt

#endif // CRT_VERTEX_H
