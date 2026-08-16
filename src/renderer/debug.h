#ifndef CRT_RENDERER_DEBUG_H
#define CRT_RENDERER_DEBUG_H

#include "renderer/types.h"
#include "renderer/common.h"

namespace crt {

// Returns final color depending on the mode
vec3f draw_debug(u8 mode, const HitInfo &hit)
{
    vec3f out = {};

    b8 display_uv     = mode & static_cast<u8>(DebugMode::UV);
    b8 display_depth  = mode & static_cast<u8>(DebugMode::DEPTH);
    b8 display_normal = mode & static_cast<u8>(DebugMode::NORMAL);

    if (display_uv)          { out = { hit.uv.u, hit.uv.v, 0.f }; }
    else if (display_depth)  { out = 1.f - clamp(hit.t / 45.f, 0.f, 1.f); }
    else if (display_normal) { out = find_normal(hit); }

    return out;
}

} // crt

#endif // CRT_RENDERER_DEBUG_H
