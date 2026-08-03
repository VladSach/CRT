#include "renderer.h"

#include "math/crtmath.h"
#include "object/Triangle.h"
#include "object/Ray.h"

#include <vector>

namespace crt {

vec3f shader(u32 x, u32 y, const DrawContext &world);

static struct RenderContext {
    vec2f resolution;
    f32 aspect_ratio;

    struct FrameData {
        vec3f cam_pos;
        mat3f cam_rot;
    } frame_data;
} ctx;

void init(u32 width, u32 height)
{
    ctx.resolution[0] = static_cast<f32>(width);
    ctx.resolution[1] = static_cast<f32>(height);

    // TODO: add check what side is bigger
    ctx.aspect_ratio = ctx.resolution[0] / ctx.resolution[1];
}

void deinit()
{
    // This page intentionally left blank.
}

void render(Image &canvas, const DrawContext &world)
{
    for (u32 row = 0; row < canvas.height; ++row) {
        for (u32 col = 0; col < canvas.width; ++col) {
            canvas.buffer[row * canvas.width + col] = shader(col, row, world);
        }
    }
}

void update_frame_data(const vec3f &cam_position, const mat3f &cam_rotation)
{
    ctx.frame_data = { cam_position, cam_rotation };
}

// Techically not a shader though
vec3f shader(u32 x, u32 y, const DrawContext &world)
{
    vec3f out = { .0f, .0f, .0f };

    vec2f coord = { static_cast<f32>(x), static_cast<f32>(y) };
    coord += .5f; // Move to pixel's center
    /* Still belive OpenGL's screen space coordinate system is
     * the best thing to come out of OpenGL */
    // coord.y = ctx.resolution.y - coord.y; // Flip image vertically

    vec2f uv = { coord.x / ctx.resolution.x, coord.y / ctx.resolution.y };

    uv = { (uv.x * 2.f) - 1.f, 1.f - (uv.y * 2.f)};
    uv.x *= ctx.aspect_ratio;

    vec3f local_dir = normalize({ uv.x, uv.y, -1.f });
    vec3f world_dir = normalize({ ctx.frame_data.cam_rot * local_dir });

    Ray ray { ctx.frame_data.cam_pos, world_dir };

    f32 t_max = INFINITY;
    for (auto &object : world.objects) {
        for (u32 i = 0; i < object.mesh.indices.size(); i+=3) {

            Triangle tri = {
                object.mesh.vertices[object.mesh.indices[i]],
                object.mesh.vertices[object.mesh.indices[i + 1]],
                object.mesh.vertices[object.mesh.indices[i + 2]],
            };

            f32 t = .0f;
            if (test_intersect(ray, tri, t) && t < t_max) {
                t_max = t;
                out = object.color;
            }
        }
    }

    // Remap from 0-1 to 0-255 range
    out *= 255.f;
    out = clamp(out, .0f, 255.f);

    return out;
}

} // crt
