#include "shading.h"

#include "raytracer.h"
#include "renderer/accel.h"
#include "renderer/common.h"
#include "renderer/material/bxdf.h"

namespace crt {

void shade_diffuse(const std::vector<RenderLight> &lights,
                   RayPayload &payload, const HitInfo &hit)
{
    vec3f out = { .0f, .0f, .0f };

    vec3f N = find_normal(hit);

    for (auto &light : lights) {
        vec3f light_dir = light.light.position - hit.p;
        f32 distance = light_dir.length();
        light_dir /= distance;

        vec3f p_fixed = fix_terminator(hit.tri, hit.p, hit.uv.u, hit.uv.v);
        Ray shadow_ray = {
            offset_ray(p_fixed, hit.tri.normal),
            light_dir
        };

        RayPayload shadow_payload = {};
        // shadow_payload.depth = payload.depth;
        shadow_payload.type = RayType::SHADOW_RAY;

        HitInfo shadow = traversal_loop(shadow_ray, shadow_payload);

        // if obstructed (i.e. in shadow)
        if (shadow.t != INFINITY && shadow.t < distance) { continue; }

        f32 sphere_area = 4.f * pi * distance * distance;
        f32 irradiance = light.light.intensity / sphere_area;
        f32 cos_law = max(.0f, dot(N, light_dir));

        vec2f tc = map_texture(hit);
        out += irradiance * hit.material.texture->sample(tc) * cos_law;
    }

    payload.color = out;
}

void shade_reflective(const Ray &ray, RayPayload &payload, const HitInfo &hit)
{
    vec3f N = find_normal(hit);

    if (dot(ray.dir, N) > 0) { N = -N; }

    Ray reflection_ray = {
        offset_ray(hit.p, hit.tri.normal),
        normalize(ray.dir - 2.f * dot(ray.dir, N) * N)
    };

    RayPayload refl_payload = {};
    refl_payload.depth = payload.depth + 1;
    refl_payload.type = RayType::REFLECTION_RAY;

    trace_ray(reflection_ray, refl_payload);

    vec2f tc = map_texture(hit);
    payload.color = refl_payload.color * hit.material.texture->sample(tc);
}

void shade_refractive(const Ray &ray, RayPayload &payload, const HitInfo &hit)
{
    f32 n1 = 1.f; // assuming incoming material is always air
    f32 n2 = hit.material.ior;

    vec3f N = find_normal(hit);

    // Swaps the IORs when leaving object
    if (dot(ray.dir, N) > 0) {
        std::swap(n1, n2);
        N = -N;
    }

    vec3f refraction = refract(ray.dir, N, n1 / n2);

    Ray reflection_ray = {
        offset_ray(hit.p, N),
        normalize(ray.dir - 2.f * dot(ray.dir, N) * N)
    };

    RayPayload refl_payload = {};
    refl_payload.depth = payload.depth + 1;
    refl_payload.type = RayType::REFLECTION_RAY;

    // on TIR no refraction
    if (refraction == 0.f) {
        trace_ray(reflection_ray, refl_payload);
        payload.color = refl_payload.color;
        return;
    }

    Ray refraction_ray = {
        offset_ray(hit.p, -N),
        normalize(refraction)
    };

    RayPayload refr_payload = {};
    refr_payload.depth = payload.depth + 1;
    refr_payload.type = RayType::REFRACTION_RAY;

    f32 F = fresnel_schlick(-dot(ray.dir, N), n1, n2);

    trace_ray(reflection_ray, refl_payload);
    trace_ray(refraction_ray, refr_payload);

    payload.color = F * refl_payload.color + (1.f - F) * refr_payload.color;
}

} // crt
