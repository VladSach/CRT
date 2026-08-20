#ifndef CRT_TRIANGLE_H
#define CRT_TRIANGLE_H

#include "Vertex.h"
#include "Ray.h"

namespace crt {

/* Convention used:
 *             V2
 *             /\
 *            /  \
 *           / v  \
 *          /      \
 *         /        \
 *     e1 /          \ e2
 *       /            \
 *      /              \
 *     /  w          u  \
 *    /__________________\
 *  V0         e0         V1
 */

struct Triangle {
    Vertex verts[3];
    vec3f normal;

    constexpr Triangle () {}

    constexpr Triangle (const vec3f &v0, const vec3f &v1, const vec3f &v2)
        : verts{ v0, v1, v2 }
    {
        calculate_normal();
    }

    constexpr Triangle (const Vertex &v0, const Vertex &v1, const Vertex &v2)
        : verts{ v0, v1, v2 }
    {
        calculate_normal();
    }

    constexpr void calculate_normal()
    {
        vec3f e0 = verts[1].pos - verts[0].pos;
        vec3f e2 = verts[2].pos - verts[1].pos;
        normal = normalize(cross(e0, e2));
    }

    constexpr vec3f V0() const { return verts[0].pos; }
    constexpr vec3f V1() const { return verts[1].pos; }
    constexpr vec3f V2() const { return verts[2].pos; }
};

/* Returns true if intersected
 *
 * In case of intersection:
 * out will contain the distance from ray's origin to intesection point
 * uv  will contain the coresponding components of barycentric coordinates
*/
b8 test_intersect(const Ray &ray,
                  const Triangle &tri, b8 cull,
                  f32 &out_t, vec2f &out_uv);

} // crt

#endif // CRT_TRIANGLE_H
