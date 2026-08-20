#include "renderer.h"

#include "debug.h"
#include "accel.h"
#include "common.h"
#include "postprocess.h"
#include "primitive/Ray.h"
#include "material/bxdf.h"
#include "raytracer/shading.h"
#include "raytracer/raytracer.h"


#include "core/JobSystem.h"

namespace crt {

struct Bucket {
    u32 x, y; // top-left coordinate
    u32 w, h; // dimensions
};

static struct RenderContext {
    vec2f resolution;
    f32 aspect_ratio;
    b8 is_landscape;

    u32 max_depth;

    vec3f bg;

    struct FrameData {
        vec3f cam_pos;
        mat3f cam_rot;

        const DrawContext *world = nullptr;
    } frame_data;

    u8 debug;

    std::vector<Bucket> buckets;
} ctx;

namespace renderer {

// Returns value in a 0-1 range
vec3f shade(u32 x, u32 y);

void init(f32 width, f32 height, const vec3f &background_color, u32 bucket_size)
{
    ctx.resolution = { width, height };
    ctx.is_landscape = width >= height;
    ctx.aspect_ratio = ctx.resolution[0] / ctx.resolution[1];

    ctx.bg = background_color;

    ctx.max_depth = 7;

    for (u32 x = 0; x < width; x += bucket_size) {
        for (u32 y = 0; y < height; y += bucket_size) {
            Bucket b;
            b.x = x;
            b.y = y;
            b.w = min(bucket_size, static_cast<u32>(width) - x);
            b.h = min(bucket_size, static_cast<u32>(height) - y);
            ctx.buckets.push_back(b);
        }
    }
}

void deinit()
{
    // This page intentionally left blank.
}

void set_debug(u8 mode)
{
    ctx.debug = mode;
}

void update_frame_data(
    const vec3f &cam_position, const mat3f &cam_rotation,
    const DrawContext &world)
{
    ctx.frame_data = { cam_position, cam_rotation, &world };

    set_accel(ctx.frame_data.world->objects);
}

void render(Image &canvas)
{
    constexpr auto remap_1_to_255 = [](const vec3f &value) {
        return clamp(value * 255.f, .0f, 255.f);
    };

    vec3f final_color = {};

    // for (u32 row = 0; row < canvas.height(); ++row) {
    //     for (u32 col = 0; col < canvas.width(); ++col) {
    //         final_color = shade(col, row);
    //         final_color = postprocess(final_color);
    //         canvas.set_pixel(col, row, remap_1_to_255(final_color));
    //     }
    // }

    assign_job(ctx.buckets, [&](const Bucket &bucket) {
        for (u32 row = 0; row < bucket.h; ++row) {
            for (u32 col = 0; col < bucket.w; ++col) {
                u32 x = bucket.x + col;
                u32 y = bucket.y + row;

                final_color = shade(x, y);
                final_color = postprocess(final_color);
                canvas.set_pixel(x, y, remap_1_to_255(final_color));
            }
        }
    });
}

vec3f shade(u32 x, u32 y)
{
    vec2f coord = { static_cast<f32>(x), static_cast<f32>(y) };
    coord += .5f; // Move to pixel's center

    vec2f uv = { coord.x / ctx.resolution.x, coord.y / ctx.resolution.y };

    uv = { (uv.x * 2.f) - 1.f, 1.f - (uv.y * 2.f)};
    uv.x *= ctx.aspect_ratio;

    vec3f local_dir = normalize({ uv.x, uv.y, -1.f });
    vec3f world_dir = normalize({ ctx.frame_data.cam_rot * local_dir });

    Ray ray = { ctx.frame_data.cam_pos, world_dir };

    RayPayload payload = {};
    payload.type = RayType::PRIMARY_RAY;

    trace_ray(ray, payload);

    return payload.color;
}

} // crt::renderer

void trace_ray(const Ray &ray, RayPayload &payload)
{
    if (payload.depth >= ctx.max_depth) { miss_shader(payload); return; }

    HitInfo hit = traversal_loop(ray, payload);

    if (hit.t == INFINITY) { miss_shader(payload); return; }

    closest_hit_shader(ray, payload, hit);
}

void miss_shader(RayPayload &payload)
{
    payload.color = ctx.bg;
}

void closest_hit_shader(const Ray &ray, RayPayload &payload, const HitInfo &hit)
{
    if (ctx.debug) { payload.color = draw_debug(ctx.debug, hit); return; }

    const std::vector<RenderLight> &lights = ctx.frame_data.world->lights;

    switch (hit.material.type) {
    case Material::Type::DIFFUSE:    { shade_diffuse(lights, payload, hit); } return;
    case Material::Type::REFLECTIVE: { shade_reflective(ray, payload, hit); } return;
    case Material::Type::REFRACTIVE: { shade_refractive(ray, payload, hit); } return;

    // Something unexpected happened
    default: { miss_shader(payload); }
    }
}

b8 any_hit_shader(RayPayload &payload, const RenderObject &object)
{
    // for shadow rays
    if (payload.type == RayType::SHADOW_RAY) {
        if (object.material.type == Material::Type::REFRACTIVE) {
            // ignore hit if refractive
            return false;
        }
    }

    // otherwise accept hit
    return true;
}

b8 intersection_shader(const Ray &ray, const Triangle &tri,
                       f32 &out_t, vec2f &out_uv)
{
    // currently only ray-triangle intersection
    return test_intersect(ray, tri, out_t, out_uv);
}

} // crt
