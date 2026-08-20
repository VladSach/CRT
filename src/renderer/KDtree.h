#ifndef CRT_KDTREE_H
#define CRT_KDTREE_H

#include "renderer/DrawContext.h"
#include "renderer/primitive/Box.h"
#include "renderer/primitive/Triangle.h"

#include <vector>

namespace crt {

class KDtree {
public:
    struct KDNode {
        Box aabb;
        i32 children[2] = { -1 };

        struct TriInfo {
            i32 obj_idx = -1; // reference to obj triangles belong to
            Triangle tri = {};
        };
        std::vector<TriInfo> triangles;

        constexpr b8 is_leaf() const
        {
            return children[0] == -1 && children[1] == -1;
        }
    };

public:
    i32 add_node(
        const Box &aabb,
        i32 left, i32 right,
        const std::vector<KDNode::TriInfo> &triangles);

    void build(i32 parent, u32 depth,
               const std::vector<KDNode::TriInfo> &triangles);

    void create(const std::vector<RenderObject> &objects);

public:
    const KDNode& get_node(u32 idx) const { return nodes_.at(idx); };

    const std::vector<KDNode>& get_nodes() const { return nodes_; };

private:
    std::vector<KDNode> nodes_;

    static constexpr u32 max_depth = 20;
    static constexpr u32 max_triangles_per_leaf = 8;
};

} // crt

#endif // CRT_KDTREE_H
