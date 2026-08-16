#ifndef CRT_DRAW_CONTEXT_H
#define CRT_DRAW_CONTEXT_H

#include "renderer/object/Mesh.h"
#include "renderer/object/Light.h"
#include "renderer/material/Material.h"

namespace crt {

struct RenderObject {
    Mesh mesh;
    Material material;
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
