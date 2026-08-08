#include "renderer.h"

#include "math/crtmath.h"
#include "object/Triangle.h"
#include "object/Ray.h"

#include <vector>

namespace crt::renderer {

vec3f shader(u32 x, u32 y, const DrawContext &world);

static struct RenderContext {
    vec2f resolution;
    f32 aspect_ratio;
    vec3f bg;

    struct FrameData {
        vec3f cam_pos;
        mat3f cam_rot;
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

void render(Image &canvas, const DrawContext &world)
{
    constexpr auto remap_1_to_255 = [](const vec3f &value) {
        return clamp(value * 255.f, .0f, 255.f);
    };

    for (u32 row = 0; row < canvas.height; ++row) {
        for (u32 col = 0; col < canvas.width; ++col) {
            canvas.buffer[row * canvas.width + col] =
                remap_1_to_255(shader(col, row, world));
        }
    }

}

void update_frame_data(const vec3f &cam_position, const mat3f &cam_rotation)
{
    ctx.frame_data = { cam_position, cam_rotation };
}

// Techically not a shader though
// Returns value in a 0-1 range
vec3f shader(u32 x, u32 y, const DrawContext &world)
{
    vec3f out = { .0f, .0f, .0f };

    vec2f coord = { static_cast<f32>(x), static_cast<f32>(y) };
    coord += .5f; // Move to pixel's center

    vec2f uv = { coord.x / ctx.resolution.x, coord.y / ctx.resolution.y };

    uv = { (uv.x * 2.f) - 1.f, 1.f - (uv.y * 2.f)};
    uv.x *= ctx.aspect_ratio;

    vec3f local_dir = normalize({ uv.x, uv.y, -1.f });
    vec3f world_dir = normalize({ ctx.frame_data.cam_rot * local_dir });

    // Find intersection pass
    Ray ray = { ctx.frame_data.cam_pos, world_dir };

    f32 t_max = INFINITY;
    Triangle hit_tri = {};
    const RenderObject *hit_object = nullptr;

    for (auto &object : world.objects) {
        for (u32 i = 0; i < object.mesh.indices.size(); i += 3) {

            Triangle tri = {
                object.mesh.vertices[object.mesh.indices[i]],
                object.mesh.vertices[object.mesh.indices[i + 1]],
                object.mesh.vertices[object.mesh.indices[i + 2]],
            };

            f32 t = .0f;
            if (test_intersect(ray, tri, t) && t < t_max) {
                t_max = t;
                hit_tri = tri;
                hit_object = &object;
            }
        }
    }

    if (!hit_object) { return ctx.bg; }

    // Shading pass
    f32 shadow_bias = 1e-4f;

    for (auto &light : world.lights) {
        vec3f light_dir = light.light.position - ray.at(t_max);
        f32 distance = light_dir.length();
        light_dir /= distance;

        Ray shadow_ray = {
            ray.at(t_max) + hit_tri.normal * shadow_bias,
            light_dir
        };

        b8 obstructed = false;
        for (auto &object : world.objects) {
            for (u32 i = 0; i < object.mesh.indices.size(); i += 3) {

                Triangle tri = {
                    object.mesh.vertices[object.mesh.indices[i]],
                    object.mesh.vertices[object.mesh.indices[i + 1]],
                    object.mesh.vertices[object.mesh.indices[i + 2]],
                };

                f32 t = .0f;
                if (test_intersect(shadow_ray, tri, t) && t < distance) {
                    obstructed = true;
                    break;
                }
            }

            if (obstructed) { break; }
        }

        if (obstructed) { continue; }

        f32 cos_law = max(.0f, dot(hit_tri.normal, light_dir));
        // f32 attenuation = 1.f / .1f * distance;
        f32 sphere_area = 4.f * pi * distance * distance;

        out += light.light.intensity / sphere_area
               // * hit_object->color
               * vec3f{ .27f, .2f, .27f } // albedo
               * cos_law;
    }

    return out;
}

} // crt
