#ifndef CRT_DRAW_CONTEXT_H
#define CRT_DRAW_CONTEXT_H

#include "renderer/object/Mesh.h"
#include "renderer/object/Light.h"
#include "renderer/primitive/Box.h"
#include "renderer/material/Material.h"

namespace crt {

struct RenderObject {
    Mesh mesh;
    Material material;
    Box aabb;
};

struct RenderLight {
    Light light;
};

struct DrawContext {
    std::vector<RenderObject> objects;
    std::vector<RenderLight> lights;
    Box bounds;
};

} // crt

#endif // CRT_DRAW_CONTEXT_H
