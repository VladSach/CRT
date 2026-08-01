#ifndef CRT_TO_STRING_H
#define CRT_TO_STRING_H

#include "math/vec3f.h"

#include <string>

namespace crt {

inline std::string to_string(const vec3f &vec)
{
    const std::string out =
        std::to_string(static_cast<u32>(vec.x)) + ' ' +
        std::to_string(static_cast<u32>(vec.y)) + ' ' +
        std::to_string(static_cast<u32>(vec.z));

    return out;
}

} // crt

#endif // CRT_TO_STRING_H
