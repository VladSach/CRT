#ifndef CRT_COMMON_H
#define CRT_COMMON_H

#include "math/crtmath.h"
#include "renderer/types.h"
#include "renderer/primitive/Triangle.h"

#include <memory>

namespace crt {

constexpr vec3f find_normal(const HitInfo &hit)
{
    vec3f out;

    f32 u = hit.uv.u;
    f32 v = hit.uv.v;

    // flat vs Phong
    if (hit.material.is_smooth) {
        out = hit.tri.verts[1].normal * u
            + hit.tri.verts[2].normal * v
            + hit.tri.verts[0].normal * (1.f - u - v);
        out = normalize(out);
    } else {
        out = hit.tri.normal;
    }

    return out;
}

// Texture mapping using barycentric weights
constexpr vec2f map_texture(const HitInfo &hit)
{
    if (hit.material.texture && hit.material.texture->type == Texture::Type::EDGES) {
        return hit.uv;
    }

    return   hit.tri.verts[1].tc * hit.uv.u
           + hit.tri.verts[2].tc * hit.uv.v
           + hit.tri.verts[0].tc * (1 - hit.uv.u - hit.uv.v);
}

// Normal points outward for rays exiting the surface, else is flipped
inline vec3f offset_ray(const vec3f &p, const vec3f &n)
{
    // Source:
    // https://link.springer.com/content/pdf/10.1007/978-1-4842-4427-2_6.pdf

    constexpr f32 origin = 1.f / 32.f;
    constexpr f32 int_scale = 256.f;
    constexpr f32 float_scale = 1.f / 65536.f;

    i32 ix = static_cast<i32>(int_scale * n.x);
    i32 iy = static_cast<i32>(int_scale * n.y);
    i32 iz = static_cast<i32>(int_scale * n.z);

    auto float_as_int = [](f32 val) -> i32 {
        i32 out;
        std::memcpy(&out, &val, sizeof(f32));
        return out;
    };

    auto int_as_float = [](i32 val) -> f32 {
        f32 out;
        std::memcpy(&out, &val, sizeof(i32));
        return out;
    };

    vec3f p_i = {
        int_as_float(float_as_int(p.x) + ((p.x < 0) ? -ix : ix)),
        int_as_float(float_as_int(p.y) + ((p.y < 0) ? -iy : iy)),
        int_as_float(float_as_int(p.z) + ((p.z < 0) ? -iz : iz))
    };

    return {
        abs(p.x) < origin ? p.x + float_scale * n.x : p_i.x,
        abs(p.y) < origin ? p.y + float_scale * n.y : p_i.y,
        abs(p.z) < origin ? p.z + float_scale * n.z : p_i.z
    };
}

constexpr vec3f fix_terminator(
        const Triangle &tri, const vec3f &p, f32 u, f32 v)
{
    // Source:
    // https://jo.dreggn.org/home/2021_terminator.pdf

    f32 w = 1.f - u - v;

    const Vertex &A = tri.verts[0];
    const Vertex &B = tri.verts[1];
    const Vertex &C = tri.verts[2];

    // get distance vectors from triangle vertices
    vec3f tmpw = p - A.pos;
    vec3f tmpu = p - B.pos;
    vec3f tmpv = p - C.pos;

    // project these onto the tangent planes defined by the shading normals
    f32 dotu = min(.0f, dot(tmpw, A.normal));
    f32 dotv = min(.0f, dot(tmpu, B.normal));
    f32 dotw = min(.0f, dot(tmpv, C.normal));

    tmpw -= dotu * A.normal;
    tmpu -= dotv * B.normal;
    tmpv -= dotw * C.normal;

    // auto project = [](const vec3f &p, const vec3f &vert, const vec3f &n) {
    //     return p - dot(p - vert, n) * n;
    // };

    // finally P' is the barycentric mean of these three
    vec3f p_curved = u * tmpu + v * tmpv + w * tmpw;
    return p + p_curved;
}

} // crt

#endif // CRT_COMMON_H
