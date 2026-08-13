#ifndef CRT_MESH_H
#define CRT_MESH_H

#include "renderer/primitive/Vertex.h"
#include <vector>

namespace crt {

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<u32> indices;

    // A "not weighted" approach to computing normals
    void compute_vertex_normals()
    {
        for (u32 i = 0; i < indices.size(); i += 3) {
            u32 i0 = indices[i];
            u32 i1 = indices[i + 1];
            u32 i2 = indices[i + 2];

            vec3f &p0 = vertices[i0].pos;
            vec3f &p1 = vertices[i1].pos;
            vec3f &p2 = vertices[i2].pos;

            vec3f n = normalize(cross(p1 - p0, p2 - p0));

            vertices[i0].normal += n;
            vertices[i1].normal += n;
            vertices[i2].normal += n;
        }

        for (auto &v : vertices) {
            v.normal = normalize(v.normal);
        }
    }
};

} // crt

#endif // CRT_MESH_H
