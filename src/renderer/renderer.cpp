#include "renderer.h"

#include "utils.h"
#include "primitive/Ray.h"

#include <vector>

namespace crt::renderer {

vec3f shade(u32 x, u32 y);
vec3f trace(const Ray &ray, u32 depth);

static struct RenderContext {
    vec2f resolution;
    f32 aspect_ratio;
    b8 is_landscape;

    vec3f bg;

    struct FrameData {
        vec3f cam_pos;
        mat3f cam_rot;

        const DrawContext *world = nullptr;
    } frame_data;

    b8 debug_uv;
    b8 debug_depth;
    b8 debug_normal;

    u8 debug;
} ctx;

void init(f32 width, f32 height, const vec3f &background_color)
{
    ctx.resolution = { width, height };
    ctx.is_landscape = width >= height;
    ctx.aspect_ratio = ctx.resolution[0] / ctx.resolution[1];

    ctx.bg = background_color;

    u8 debug_mode = 0;
    // debug_mode |= static_cast<u8>(DebugMode::UV);
    // debug_mode |= static_cast<u8>(DebugMode::DEPTH);
    // debug_mode |= static_cast<u8>(DebugMode::NORMAL);
    set_debug(debug_mode);
}

void deinit()
{
    // This page intentionally left blank.
}

void set_debug(u8 mode)
{
    ctx.debug = mode;
}

void render(Image &canvas)
{
    constexpr auto remap_1_to_255 = [](const vec3f &value) {
        return clamp(value * 255.f, .0f, 255.f);
    };

    for (u32 row = 0; row < canvas.height(); ++row) {
        for (u32 col = 0; col < canvas.width(); ++col) {
            canvas.set_pixel(col, row, remap_1_to_255(shade(col, row)));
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
    vec2f uv = {}; // barycentric
    Triangle tri = {};
    const RenderObject *object = nullptr;
};

vec3f find_normal(const HitInfo &hit)
{
    vec3f out;

    f32 u = hit.uv.u;
    f32 v = hit.uv.v;

    // flat vs Phong
    if (hit.object->material.is_smooth) {
        out = hit.tri.verts[1].normal * u
            + hit.tri.verts[2].normal * v
            + hit.tri.verts[0].normal * (1.f - u - v);
        out = normalize(out);
    } else {
        out = hit.tri.normal;
    }

    return out;
}

HitInfo check_intersection(const Ray &ray, const std::vector<RenderObject> &objects)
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
            vec2f uv = {};
            if (test_intersect(ray, tri, t, uv) && t < out.t) {
                out.t = t;
                out.uv = uv;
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

    vec3f N = find_normal(hit);

    for (auto &light : ctx.frame_data.world->lights) {
        vec3f light_dir = light.light.position - p;
        f32 distance = light_dir.length();
        light_dir /= distance;

        vec3f p_fixed = fix_terminator(hit.tri, p, hit.uv.u, hit.uv.v);
        Ray shadow_ray = {
            offset_ray(p_fixed, hit.tri.normal),
            light_dir
        };

        HitInfo shadow = check_intersection(shadow_ray, ctx.frame_data.world->objects);

        // if obstructed (i.e. in shadow)
        b8 obstructed = shadow.object
            && shadow.t < distance
            && shadow.object->material.type != Material::Type::REFRACTIVE;
        if (obstructed) { continue; }

        f32 sphere_area = 4.f * pi * distance * distance;
        f32 irradiance = light.light.intensity / sphere_area;
        f32 cos_law = max(.0f, dot(N, light_dir));

        out += irradiance * hit.object->material.albedo * cos_law;
    }

    return out;
}

vec3f shade_reflective(const Ray &ray, const HitInfo &hit, f32 depth)
{
    vec3f N = find_normal(hit);

    if (dot(ray.dir, N) > 0) { N = -N; }

    Ray reflection_ray = {
        offset_ray(ray.at(hit.t), hit.tri.normal),
        normalize(ray.dir - 2.f * dot(ray.dir, N) * N)
    };

    return trace(reflection_ray, depth - 1) * hit.object->material.albedo;
}

// Schlick aproximation
constexpr f32 fresnel_schlick(f32 cos_theta, f32 n1, f32 n2)
{
    f32 r0 = (n1 - n2) / (n1 + n2);
    r0 *= r0;
    f32 x = 1.f - cos_theta;
    return r0 + (1.f - r0) * x * x * x * x * x;
    // return .5f * x * x * x * x * x;
}

// Snell's law refraction
// Returns zero vector on total internal reflection
vec3f refract(const vec3f &incident, const vec3f &norm, f32 ratio)
{
    // incidental angle
    f32 cos_theta = -dot(incident, norm);

    // transmitted angle
    f32 sin2_theta = ratio * ratio * (1.f - cos_theta * cos_theta);

    // beyond critical angle == no refraction
    if (sin2_theta > 1.f) { return 0.f; }

    f32 cos_theta_t = sqrt(1.f - sin2_theta);
    return ratio * incident + (ratio * cos_theta - cos_theta_t) * norm;
}


vec3f shade_refractive(const Ray &ray, const HitInfo &hit, u32 depth)
{
    f32 n1 = 1.f; // assuming incoming material is always air
    f32 n2 = hit.object->material.ior;

    vec3f N = find_normal(hit);

    // Swaps the IORs when leaving object
    if (dot(ray.dir, N) > 0) {
        std::swap(n1, n2);
        N = -N;
    }

    vec3f refraction = refract(ray.dir, N, n1 / n2);

    Ray reflection_ray = {
        offset_ray(ray.at(hit.t), N),
        normalize(ray.dir - 2.f * dot(ray.dir, N) * N)
    };

    // on TIR no refraction
    if (refraction == 0.f) { return trace(reflection_ray, depth - 1); }

    Ray refraction_ray = {
        offset_ray(ray.at(hit.t), -N),
        normalize(refraction)
    };

    f32 F = fresnel_schlick(-dot(ray.dir, N), n1, n2);

    vec3f reflected_color = trace(reflection_ray, depth - 1);
    vec3f refracted_color = trace(refraction_ray, depth - 1);

    return F * reflected_color + (1.f - F) * refracted_color;
}

vec3f draw_debug(const HitInfo &hit)
{
    vec3f out = {};

    b8 display_uv     = ctx.debug & static_cast<u8>(DebugMode::UV);
    b8 display_depth  = ctx.debug & static_cast<u8>(DebugMode::DEPTH);
    b8 display_normal = ctx.debug & static_cast<u8>(DebugMode::NORMAL);

    if (display_uv)          { out = { hit.uv.u, hit.uv.v, 0.f }; }
    else if (display_depth)  { out = 1.f - clamp(hit.t / 45.f, 0.f, 1.f); }
    else if (display_normal) { out = find_normal(hit); }

    return out;
}

vec3f trace(const Ray &ray, u32 depth)
{
    if (!depth) { return ctx.bg; }

    HitInfo hit = check_intersection(ray, ctx.frame_data.world->objects);

    if (!hit.object) { return ctx.bg; }

    if (ctx.debug) { return draw_debug(hit); }

    switch (hit.object->material.type) {
    case Material::Type::DIFFUSE:    { return shade_diffuse(hit, ray.at(hit.t)); }
    case Material::Type::REFLECTIVE: { return shade_reflective(ray, hit, depth); }
    case Material::Type::REFRACTIVE: { return shade_refractive(ray, hit, depth); }

    // Something unexpected happened
    default: { return ctx.bg; }
    }
}

// Returns value in a 0-1 range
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

    return trace(ray, 5);
}

} // crt::renderer
