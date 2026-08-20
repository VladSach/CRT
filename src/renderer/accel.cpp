#include "accel.h"

#include "raytracer/raytracer.h"
#include "renderer/KDtree.h"
#include "renderer/primitive/Box.h"

namespace crt {

static KDtree tree;
static const std::vector<RenderObject> *objects = nullptr;

void set_accel(const std::vector<RenderObject> &in_objects)
{
    objects = &in_objects;
    tree.create(in_objects);
}

HitInfo simple_traversal(const Ray &ray, RayPayload &payload)
{
    HitInfo out;

    for (auto &object : *objects) {
        // check agains accel
        // if (!test_intersect(ray, object.aabb, out.t)) { continue; }

        for (u32 i = 0; i < object.mesh.indices.size(); i += 3) {
            Triangle tri = {
                object.mesh.vertices[object.mesh.indices[i]],
                object.mesh.vertices[object.mesh.indices[i + 1]],
                object.mesh.vertices[object.mesh.indices[i + 2]],
            };

            f32 t = .0f;
            vec2f uv = {};

            // check if intersected
            if (!intersection_shader(ray, tri, object.material.culling, t, uv)) { continue; }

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

HitInfo accel_traversal(const Ray &ray, RayPayload &payload)
{
    HitInfo out;

    i32 stack[64] = {};
    u32 stack_size = 0;

    stack[stack_size++] = 0;

    while (stack_size > 0) {
        i32 current_idx = stack[--stack_size];

        auto &node = tree.get_node(current_idx);

        if (!test_intersect(ray, node.aabb, out.t)) { continue; }

        if (node.is_leaf()) {
            // test all triangles in node
            for (auto &info : node.triangles) {
                const RenderObject &object = objects->at(info.obj_idx);

                f32 t = .0f;
                vec2f uv = {};

                // check if intersected
                if (!intersection_shader(ray, info.tri, object.material.culling, t, uv)) { continue; }

                // skip if not closest hit
                if (t > out.t) { continue; }

                // decide what to do if not opaque object
                if (!any_hit_shader(payload, object)) { continue; }

                // update closest hit data
                out.t = t;
                out.p = ray.at(t);
                out.tri = info.tri;
                out.uv = uv;
                out.material = object.material;

                // if accepted hit with shadow ray - early out
                if (payload.type == RayType::SHADOW_RAY) { return out; }
            }
        } else {
            if (node.children[0] != -1) { stack[stack_size++] = node.children[0]; }
            if (node.children[1] != -1) { stack[stack_size++] = node.children[1]; }
        }
    }

    return out;
}

HitInfo traversal_loop(const Ray &ray, RayPayload &payload)
{
    // return simple_traversal(ray, payload);
    return accel_traversal(ray, payload);
}

} // crt
