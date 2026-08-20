#ifndef CRT_RAYTRACER_H
#define CRT_RAYTRACER_H

#include "renderer/types.h"
#include "renderer/DrawContext.h"

namespace crt {

// WARN: Just a conventient mental model not a DXR 1 to 1
// Plus, obviously, non of these are "real" shaders

void trace_ray(const Ray &ray, RayPayload &payload);

// Dispatches rays
// void ray_generation_shader();

// Defines behavior when ray hits geometry
void closest_hit_shader(const Ray &ray, RayPayload &pload, const HitInfo &hit);

// Defines behavior when ray misses geometry
void miss_shader(RayPayload &payload);

// Defines logic for transparent geometry
b8 any_hit_shader(RayPayload &payload, const RenderObject &object);

// Defines intersection logic
b8 intersection_shader(const Ray &ray, const Triangle &tri, b8 cull,
                       f32 &out_t, vec2f &out_uv);

} // crt

#endif // CRT_RAYTRACER_H
