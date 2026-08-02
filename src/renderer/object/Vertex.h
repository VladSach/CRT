#ifndef CRT_VERTEX_H
#define CRT_VERTEX_H

#include "math/vec3f.h"

namespace crt {

struct Vertex {
    vec3f pos;

    constexpr b8 operator ==(const Vertex &other) const {
        return (
            this->pos == other.pos
        );
    }
};

} // crt

#endif // CRT_VERTEX_H
