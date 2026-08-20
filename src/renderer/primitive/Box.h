#ifndef CRT_BOX_H
#define CRT_BOX_H

#include "Ray.h"
#include "math/crtmath.h"

#include <utility>

namespace crt {

struct Box {
    vec3f min = { .0f, .0f, .0f };
    vec3f max = { .0f, .0f, .0f };

    constexpr vec3f center() const { return (min + max) * .5f; }

    constexpr void expand(const vec3f &p)
    {
        min = {
            crt::min(min.x, p.x),
            crt::min(min.y, p.y),
            crt::min(min.z, p.z)
        };
        max = {
            crt::max(max.x, p.x),
            crt::max(max.y, p.y),
            crt::max(max.z, p.z)
        };
    }

    constexpr void merge(const Box &other)
    {
        expand(other.min);
        expand(other.max);
    }
};

// Slab method
constexpr b8 test_intersect(const Ray &ray, const Box &box, f32 max_t)
{
    vec2f t_minmax = { 0.f, max_t };
    for (u32 axis = 0; axis < 3; ++axis) {
        f32 inv_d = 1.f / ray.dir[axis];

        f32 t_min = (box.min[axis] - ray.origin[axis]) * inv_d;
        f32 t_max = (box.max[axis] - ray.origin[axis]) * inv_d;

        if (inv_d < .0f) { std::swap(t_min, t_max); }

        t_min = std::max(t_minmax[0], t_min);
        t_max = std::min(t_minmax[1], t_max);

        if (t_max <= t_min) { return false; }
    }

    return true;
}

} // crt

#endif // CRT_BOX_H
