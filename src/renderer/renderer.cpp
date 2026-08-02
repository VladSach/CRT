#include "renderer.h"

#include "math/crtmath.h"
#include "object/Triangle.h"
#include "object/Ray.h"

#include <vector>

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


b8 test_intersect(const Ray &ray, const Triangle &tri, f32 &out)
{
    constexpr f32 epsilon = 1e-8f;

    f32 proj = dot(tri.normal, ray.dir);
    f32 dist = dot(tri.V0(), tri.normal);

    if (abs(proj) < epsilon || dist >= .0f) { return false; }

    f32 t = dist / proj;

    // ray parametric equation
    vec3f p = ray.origin + t * ray.dir;

    vec3f v0p = p - tri.V0();
    vec3f v1p = p - tri.V1();
    vec3f v2p = p - tri.V2();

    vec3f e0 = tri.V1() - tri.V0();
    vec3f e1 = tri.V2() - tri.V1();
    vec3f e2 = tri.V0() - tri.V2();

    if (dot(tri.normal, cross(e0, v0p)) < .0f) { return false; }
    if (dot(tri.normal, cross(e1, v1p)) < .0f) { return false; }
    if (dot(tri.normal, cross(e2, v2p)) < .0f) { return false; }

    out = t;

    return true;
}

// Techically not a shader though
vec3f shader(u32 x, u32 y)
{
    vec3f out = {};

    vec2f coord = { static_cast<f32>(x), static_cast<f32>(y) };
    coord += .5f; // Move to pixel's center
    /* Still belive OpenGL's screen space coordinate system is
     * the best thing to come out of OpenGL */
    // coord.y = ctx.resolution.y - coord.y; // Flip image vertically

    vec2f uv = { coord.x / ctx.resolution.x, coord.y / ctx.resolution.y };

    uv = { (uv.x * 2.f) - 1.f, 1.f - (uv.y * 2.f)};
    uv.x *= ctx.resolution.x / ctx.resolution.y;


    out = { .0f, .0f, .0f };

    Ray ray {
        { .0f, .0f, .0f},
        normalize({ uv.x, uv.y, -1.f })
    };

    Triangle task1 {
        { -1.75f, -1.75f, -3.f },
        {  1.75f, -1.75f, -3.f },
        {   .0f,   1.75f, -3.f },
    };

    Triangle task2 {
        {  3.5f,  3.1f, -7.f },
        {  4.1f,  3.4f, -7.f },
        {  3.4f,  3.6f, -7.f },
    };

    auto add_hexagon = [](std::vector<Triangle> &t) {
        constexpr vec3f verts[] = {
            {   .0f,   1.75f, -3.f },
            {  1.51f,   .87f, -3.f },
            {  1.51f,  -.87f, -3.f },
            {   .0f,  -1.75f, -3.f },
            { -1.51f,  -.87f, -3.f },
            { -1.51f,   .87f, -3.f },
        };

        constexpr vec3f c = { 0.f, 0.f, -3.f };

        t.push_back({ c, verts[1], verts[0] });
        t.push_back({ c, verts[2], verts[1] });
        t.push_back({ c, verts[3], verts[2] });
        t.push_back({ c, verts[4], verts[3] });
        t.push_back({ c, verts[5], verts[4] });
        t.push_back({ c, verts[0], verts[5] });
    };

    // Task 3
    std::vector<Triangle> triangles;
    // triangles.push_back(task1);
    triangles.push_back(task2);

    // Task 4
    add_hexagon(triangles);

    f32 t_max = INFINITY;
    for (auto &tri : triangles) {
        f32 t = .0f;

        if (test_intersect(ray, tri, t) && t < t_max) {
            t_max = t;
            out = { 1.0f, 1.0f, 1.0f };
        }
    }

    // Remap from 0-1 to 0-255 range
    out *= 255.f;
    out = clamp(out, .0f, 255.f);

    return out;
}

} // crt
