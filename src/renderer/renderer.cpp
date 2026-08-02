#include "renderer.h"

#include "math/crtmath.h"

#include <vector>
#include <sstream>

namespace crt {

vec3f shader(u32 x, u32 y);

static struct RenderContext {
    vec2f resolution;
    // f32 aspect_ratio;

    std::vector<vec3f> rays;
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

    std::stringstream ss;
    ss << "Rays fired:\n";
    for (u32 i = 0; i < ctx.rays.size(); ++i) {
        vec3f &ray = ctx.rays.at(i);
        ss << i << ". Origin: (0, 0, 0), Direction: ("
                  << ray.x << ", " << ray.y << ", " << ray.z << ")\n";
    }
    std::cout << ss.str();
}

// Techically not a shader though
vec3f shader(u32 x, u32 y)
{
    vec3f out = {};

    vec2f coord = { static_cast<f32>(x), static_cast<f32>(y) };
    coord += .5f; // Move to pixel's center
    coord.y = ctx.resolution.y - coord.y; // Flip image vertically

    vec2f uv = { coord.x / ctx.resolution.x, coord.y / ctx.resolution.y };

    uv = { (uv.x * 2.f) - 1.f, 1.f - (uv.y * 2.f)};
    uv.x *= ctx.resolution.x / ctx.resolution.y;

    vec3f ray = { uv.x, uv.y, -1.f };
    ray = normalize(ray);

    ctx.rays.push_back(ray);

    out = { abs(ray.x), abs(ray.y), 1.f };
    // out = { uv.x, uv.y, 0.f };

    // Remap from 0-1 to 0-255 range
    out *= 255.f;
    out = clamp(out, .0f, 255.f);

    return out;
}

} // crt
