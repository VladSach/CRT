#ifndef CRT_MESH_H
#define CRT_MESH_H

#include "Vertex.h"
#include <vector>

namespace crt {

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<u32> indices;
};

} // crt

#endif // CRT_MESH_H
