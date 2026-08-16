#ifndef CRT_TO_STRING_H
#define CRT_TO_STRING_H

#include "math/vec3f.h"
#include "renderer/material/Material.h"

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

constexpr const char* to_string(Material::Type type)
{
    constexpr const char* lookup_type[] = {
        "diffuse",
        "reflective",
        "refractive",
        "constant"

        "max type"
    };

    return lookup_type[static_cast<u32>(type)];
}

constexpr const char* to_string(Texture::Type type)
{
    constexpr const char* lookup_type[] = {
        "albedo",
        "edges",
        "checker",
        "bitmap",

        "max type"
    };

    return lookup_type[static_cast<u32>(type)];
}

} // crt

#endif // CRT_TO_STRING_H
