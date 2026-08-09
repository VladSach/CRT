#ifndef CRT_MATERIAL_H
#define CRT_MATERIAL_H

#include "math/vec3f.h"

namespace crt {

struct Material {
    enum class Type {
        DIFFUSE = 0,
        REFLECTIVE,

        MAX_MATERIAL_TYPE
    } type = Type::MAX_MATERIAL_TYPE;

    vec3f albedo = .0f;
    b8 is_smooth = false;
};

}

#endif // CRT_MATERIAL_H
