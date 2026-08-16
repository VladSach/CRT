#ifndef CRT_MATERIAL_H
#define CRT_MATERIAL_H

#include "Texture.h"
#include "math/vec3f.h"

namespace crt {

struct Material {
    enum class Type {
        DIFFUSE = 0,
        REFLECTIVE,
        REFRACTIVE,
        CONSTANT,

        MAX_MATERIAL_TYPE
    } type = Type::MAX_MATERIAL_TYPE;

    b8 is_smooth = false;
    f32 ior = 1.f;
    Texture *texture;
};

}

#endif // CRT_MATERIAL_H
