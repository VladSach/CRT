#include "accel.h"

#include "raytracer/raytracer.h"
#include "renderer/primitive/Box.h"

namespace crt {

static const std::vector<RenderObject> *accel = nullptr;

void set_accel(const std::vector<RenderObject> &objects)
{
    accel = &objects;
}

HitInfo traversal_loop(const Ray &ray, RayPayload &payload)
{
    HitInfo out;

    for (auto &object : *accel) {
        // check agains accel
        if (!test_intersect(ray, object.aabb, out.t)) { continue; }

        for (u32 i = 0; i < object.mesh.indices.size(); i += 3) {
            Triangle tri = {
                object.mesh.vertices[object.mesh.indices[i]],
                object.mesh.vertices[object.mesh.indices[i + 1]],
                object.mesh.vertices[object.mesh.indices[i + 2]],
            };

            f32 t = .0f;
            vec2f uv = {};

            // check if intersected
            if (!intersection_shader(ray, tri, t, uv)) { continue; }

            // skip if not closest hit
            if (t > out.t) { continue; }

            // decide what to do if not opaque object
            if (!any_hit_shader(payload, object)) { continue; }

            // update closest hit data
            out.t = t;
            out.p = ray.at(t);
            out.tri = tri;
            out.uv = uv;
            out.material = object.material;

            // if accepted hit with shadow ray - early out
            if (payload.type == RayType::SHADOW_RAY) { return out; }
        }
    }

    return out;
}

} // crt
