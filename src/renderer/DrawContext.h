#ifndef CRT_DRAW_CONTEXT_H
#define CRT_DRAW_CONTEXT_H

#include "renderer/object/Mesh.h"
#include "renderer/object/Light.h"

namespace crt {

struct RenderObject {
    Mesh mesh;

    // Material
    vec3f color;
};

struct RenderLight {
    Light light;
};

struct DrawContext {
    std::vector<RenderObject> objects;
    std::vector<RenderLight> lights;
};

} // crt

#endif // CRT_DRAW_CONTEXT_H
