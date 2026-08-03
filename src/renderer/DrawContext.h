#ifndef CRT_DRAW_CONTEXT_H
#define CRT_DRAW_CONTEXT_H

#include "renderer/object/Mesh.h"

namespace crt {

struct RenderObject {
    Mesh mesh;

    // Material
    vec3f color;
};

struct DrawContext {
    std::vector<RenderObject> objects;
};

} // crt

#endif // CRT_DRAW_CONTEXT_H
