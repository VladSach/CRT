#include "renderer.h"

#include "math/crtmath.h"

namespace crt {

vec3f shader(u32 x, u32 y);

static struct RenderContext {
    vec2f resolution;
    // f32 aspect_ratio;
} ctx;

void init(u32 width, u32 height)
{
    ctx.resolution[0] = static_cast<f32>(width);
    ctx.resolution[1] = static_cast<f32>(height);

    // ctx.aspect_ratio = width / height;
}

void deinit()
{
    // This page intentionally left blank.
}

void render(Image &canvas)
{
    for (u32 row = 0; row < canvas.height; ++row) {
        for (u32 col = 0; col < canvas.width; ++col) {
            canvas.buffer[row * canvas.width + col] = shader(col, row);
        }
    }
}

f32 sdf_heart(vec2f p)
{
    // Source: https://iquilezles.org/articles/distfunctions2d/
    p.x = abs(p.x);

    auto dot2 = [](const vec2f &v){ return dot(v, v); };

    if (p.y + p.x > 1.) {
        return sqrt(dot2(p - vec2f(.25f, .75f))) - sqrt(2.f) / 4.f;
    }

    return sqrt(min(dot2(p - vec2f(.0f, 1.f)),
                    dot2(p - .5f * max(p.x + p.y, .0f)))) * sign(p.x - p.y);
}

// Techically not a shader though
vec3f shader(u32 x, u32 y)
{
    vec3f out = {};

    /* ========== Defines ========== */
    vec2f coord = { static_cast<f32>(x), static_cast<f32>(y) };
    coord += .5f; // Move to pixel's center
    coord.y = ctx.resolution.y - coord.y; // Flip image vertically

    vec2f uv = { coord.x / ctx.resolution.x, coord.y / ctx.resolution.y };
    // uv.x *= ctx.resolution.x / ctx.resolution.y;

    constexpr vec3f red        = { 1.f, .0f, .0f };
    constexpr vec3f green      = { .0f, 1.f, .0f };
    constexpr vec3f blue       = { .0f, .0f, 1.f };
    constexpr vec3f oxley      = { .46f, .60f, .47f };
    constexpr vec3f cornflower = { .39f, .58f, .92f };

    /* ========== Task 1: Rectangles ========== */
    // constexpr vec2f grid_size = { 5.f, 6.f };
    //
    // vec2f grid = uv * grid_size;
    // vec2f cell_idx = floor(grid);
    // // vec2f cell_uv  = fract(grid);
    // f32 cell_id = cell_idx.y * grid_size.x + cell_idx.x;
    //
    // // From Book of Shaders
    // auto random = [](const vec2f &v) {
    //     return fract(sin(dot(v, vec2f(12.9898f, 78.233f))) * 43758.5453123f);
    // };
    //
    // out = {
    //     random(cell_id),
    //     random(cell_id + vec2f(1.f, 3.f)),
    //     random(cell_id + vec2f(3.f, 7.f))
    // };

    /* ========== Task 2: SDF Heart ========== */
    vec2f p = (coord * 2.f - ctx.resolution) / ctx.resolution.y;
    p.y += .5f;

    f32 d = sdf_heart(p);
    out = (d > .0f) ? oxley : cornflower;

    // Remap from 0-1 to 0-255 range
    out *= 255.f;
    out = clamp(out, .0f, 255.f);

    return out;
}

} // crt
