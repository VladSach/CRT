#ifndef CRT_RENDERER_TYPES_H
#define CRT_RENDERER_TYPES_H

#include "math/crtmath.h"
#include "primitive/Triangle.h"
#include "material/Material.h"

namespace crt {

enum class RayType {
    PRIMARY_RAY = 0,
    SHADOW_RAY,
    REFLECTION_RAY,
    REFRACTION_RAY,

    MAX_RAY_TYPE
};

struct RayPayload {
    vec3f color = .0f;
    u32 depth = 0;

    RayType type = RayType::MAX_RAY_TYPE;
};

struct HitInfo {
    f32 t = INFINITY;
    vec3f p = {}; // hit point
    Triangle tri = {};

    vec2f uv = {}; // barycentric
    Material material = {};
};

enum class DebugMode : u8 {
    UV     = 1 << 1,
    DEPTH  = 1 << 2,
    NORMAL = 1 << 3,
};

}

#endif // CRT_RENDERER_TYPES_H
