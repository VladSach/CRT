#ifndef CRT_LIGHT_H
#define CRT_LIGHT_H

#include "math/vec3f.h"

namespace crt {

struct Light {
    vec3f position;
    f32 intensity;
};

}; // crt

#endif // CRT_LIGHT_H
