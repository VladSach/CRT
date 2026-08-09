#include "renderer.h"

#include "math/crtmath.h"
#include "object/Triangle.h"
#include "object/Ray.h"

#include <vector>

namespace crt::renderer {

vec3f shader(u32 x, u32 y);

static struct RenderContext {
    vec2f resolution;
    f32 aspect_ratio;
    vec3f bg;

    struct FrameData {
        vec3f cam_pos;
        mat3f cam_rot;

        const DrawContext *world = nullptr;
    } frame_data;
} ctx;

void init(f32 width, f32 height, const vec3f &background_color)
{
    ctx.resolution = { width, height };
    // TODO: add check which side is bigger
    ctx.aspect_ratio = ctx.resolution[0] / ctx.resolution[1];

    ctx.bg = background_color;
}

void deinit()
{
    // This page intentionally left blank.
}

void render(Image &canvas)
{
    constexpr auto remap_1_to_255 = [](const vec3f &value) {
        return clamp(value * 255.f, .0f, 255.f);
    };

    for (u32 row = 0; row < canvas.height; ++row) {
        for (u32 col = 0; col < canvas.width; ++col) {
            canvas.buffer[row * canvas.width + col] =
                remap_1_to_255(shader(col, row));
        }
    }
}

void update_frame_data(
    const vec3f &cam_position, const mat3f &cam_rotation,
    const DrawContext &world)
{
    ctx.frame_data = { cam_position, cam_rotation, &world };
}

struct HitInfo {
    f32 t = INFINITY;
    Triangle tri = {};
    const RenderObject *object = nullptr;
};

HitInfo test_intersect(const Ray &ray, const std::vector<RenderObject> &objects)
{
    HitInfo out;

    for (auto &object : objects) {
        for (u32 i = 0; i < object.mesh.indices.size(); i += 3) {
            Triangle tri = {
                object.mesh.vertices[object.mesh.indices[i]],
                object.mesh.vertices[object.mesh.indices[i + 1]],
                object.mesh.vertices[object.mesh.indices[i + 2]],
            };

            f32 t = .0f;
            if (test_intersect(ray, tri, t) && t < out.t) {
                out.t = t;
                out.tri = tri;
                out.object = &object;
            }
        }
    }

    return out;
}

vec3f shade_diffuse(const HitInfo &hit, const vec3f &p)
{
    vec3f out = { .0f, .0f, .0f };

    // Calcultes the hit triangle's Barycentric coordinates
    vec3f v0p = p - hit.tri.V0();
    vec3f v1p = p - hit.tri.V1();
    vec3f v2p = p - hit.tri.V2();

    vec3f e0 = hit.tri.V1() - hit.tri.V0();
    vec3f e1 = hit.tri.V2() - hit.tri.V1();
    vec3f e2 = hit.tri.V0() - hit.tri.V2();

    f32 u = cross(v0p, e2).length() / cross(e0, e2).length();
    f32 v = cross(e0, v0p).length() / cross(e0, e2).length();

    vec3f hit_normal = hit.tri.verts[1].normal * u
                     + hit.tri.verts[2].normal * v
                     + hit.tri.verts[0].normal * (1.f - u - v);

    hit_normal = normalize(hit_normal);

    // flat vs phong
    hit_normal = hit.object->material.is_smooth ? hit_normal : hit.tri.normal;

    // Task 1
    // return { u, v, .0f };

    f32 shadow_bias = 1e-2f;

    for (auto &light : ctx.frame_data.world->lights) {
        vec3f light_dir = light.light.position - p;
        f32 distance = light_dir.length();
        light_dir /= distance;

        Ray shadow_ray = {
            p + hit.tri.normal * shadow_bias,
            light_dir
        };

        HitInfo shadow = test_intersect(shadow_ray, ctx.frame_data.world->objects);

        // if obstructed (i.e. in shadow)
        if (shadow.object && shadow.t < distance) { continue; }

        f32 sphere_area = 4.f * pi * distance * distance;
        f32 irradiance = light.light.intensity / sphere_area;
        f32 cos_law = max(.0f, dot(hit_normal, light_dir));

        out += irradiance * hit.object->material.albedo * cos_law;
    }

    return out;
}

vec3f trace(const Ray &ray, u32 depth)
{
    if (!depth) { return ctx.bg; }

    HitInfo hit = test_intersect(ray, ctx.frame_data.world->objects);

    if (!hit.object) { return ctx.bg; }

    switch (hit.object->material.type) {
    case Material::Type::DIFFUSE: {
        return shade_diffuse(hit, ray.at(hit.t));
    } break;
    case Material::Type::REFLECTIVE: {
        Ray reflection_ray = {
            ray.at(hit.t),
            ray.dir - 2.f * dot(ray.dir, hit.tri.normal) * hit.tri.normal
        };
        return trace(reflection_ray, depth - 1) * hit.object->material.albedo;
    } break;

    // Something unexpected happend
    default: { return ctx.bg; }
    }
}

// Techically not a shader though
// Returns value in a 0-1 range
vec3f shader(u32 x, u32 y)
{
    vec2f coord = { static_cast<f32>(x), static_cast<f32>(y) };
    coord += .5f; // Move to pixel's center

    vec2f uv = { coord.x / ctx.resolution.x, coord.y / ctx.resolution.y };

    uv = { (uv.x * 2.f) - 1.f, 1.f - (uv.y * 2.f)};
    uv.x *= ctx.aspect_ratio;

    vec3f local_dir = normalize({ uv.x, uv.y, -1.f });
    vec3f world_dir = normalize({ ctx.frame_data.cam_rot * local_dir });

    Ray ray = { ctx.frame_data.cam_pos, world_dir };

    return trace(ray, 5);
}

} // crt
