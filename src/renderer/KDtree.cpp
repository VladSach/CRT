#include "KDtree.h"

namespace crt {

constexpr Box compute_triangle_aabb(const Triangle &tri)
{
    Box box;
    box.expand(tri.V0());
    box.expand(tri.V1());
    box.expand(tri.V2());
    return box;
}

Box compute_object_aabb(const Mesh &mesh)
{
    Box box;
    for (u32 i = 0; i < mesh.indices.size(); i += 3) {
        Triangle tri = {
            mesh.vertices[mesh.indices[i]],
            mesh.vertices[mesh.indices[i + 1]],
            mesh.vertices[mesh.indices[i + 2]],
        };
        box.merge(compute_triangle_aabb(tri));
    }
    return box;
}

constexpr void split_aabb(const Box &box, u32 axis, Box &out_a, Box &out_b)
{
    f32 split_plane = box.center()[axis];

    out_a = box;
    out_b = box;

    out_a.max[axis] = split_plane;
    out_b.min[axis] = split_plane;
}

i32 KDtree::add_node(
        const Box &aabb,
        i32 left, i32 right,
        const std::vector<KDNode::TriInfo> &triangles)
{
    nodes_.push_back({ aabb, { left, right }, triangles });
    return static_cast<i32>(nodes_.size() - 1);
}

void KDtree::build(i32 parent, u32 depth,
                   const std::vector<KDNode::TriInfo> &triangles)
{
    if (depth >= max_depth || triangles.size() <= max_triangles_per_leaf) {
        nodes_[parent].triangles = triangles;
        return;
    }

    u32 axis = depth % 3;

    Box left, right;
    split_aabb(nodes_[parent].aabb, axis, left, right);

    std::vector<KDNode::TriInfo> left_triangles;
    std::vector<KDNode::TriInfo> right_triangles;

    for (auto &info : triangles) {
        Box tri_aabb = compute_triangle_aabb(info.tri);

        if (test_overlap(tri_aabb, left))  { left_triangles.push_back(info); }
        if (test_overlap(tri_aabb, right)) { right_triangles.push_back(info); }
    }

    if (!left_triangles.empty()) {
        i32 left_idx = add_node(left, -1, -1, {});
        nodes_[parent].children[0] = left_idx;
        build(left_idx, depth + 1, left_triangles);
    }

    if (!right_triangles.empty()) {
        i32 right_idx = add_node(right, -1, -1, {});
        nodes_[parent].children[1] = right_idx;
        build(right_idx, depth + 1, right_triangles);
    }
}

void KDtree::create(const std::vector<RenderObject> &objects)
{
    Box scene_bounds;
    std::vector<KDNode::TriInfo> scene_triangles;

    for (i32 obj_idx = 0; obj_idx < objects.size(); ++ obj_idx) {
        const Mesh &mesh = objects.at(obj_idx).mesh;

        scene_bounds.merge(compute_object_aabb(mesh));

        for (u32 i = 0; i < mesh.indices.size(); i += 3) {
            Triangle tri = {
                mesh.vertices[mesh.indices[i]],
                mesh.vertices[mesh.indices[i + 1]],
                mesh.vertices[mesh.indices[i + 2]],
            };
            scene_triangles.push_back({ obj_idx, tri });
        }
    }

    i32 root_idx = add_node(scene_bounds, -1, -1, {});
    build(root_idx, 0, scene_triangles);
}

} // crt
