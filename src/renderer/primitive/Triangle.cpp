#include "Triangle.h"

#include <utility>

namespace crt {

static constexpr f32 epsilon = 1e-8f;

b8 pineda(const Ray &ray, const Triangle &tri, b8 cull,
          f32 &out_t, vec2f &out_uv)
{
    // Source:
    // https://www.cs.drexel.edu/~deb39/Classes/Papers/comp175-06-pineda.pdf

    f32 proj = dot(tri.normal, ray.dir);
    f32 dist = dot(tri.V0() - ray.origin, tri.normal);

    if (abs(proj) < epsilon) { return false; }

    f32 t = dist / proj;
    if (t < epsilon) { return false; }

    vec3f p = ray.at(t);

    vec3f v0p = p - tri.V0();
    vec3f v1p = p - tri.V1();
    vec3f v2p = p - tri.V2();

    vec3f e0 = tri.V1() - tri.V0();
    vec3f e1 = tri.V2() - tri.V1();
    vec3f e2 = tri.V0() - tri.V2();

    if (dot(tri.normal, cross(e0, v0p)) < .0f) { return false; }
    if (dot(tri.normal, cross(e1, v1p)) < .0f) { return false; }
    if (dot(tri.normal, cross(e2, v2p)) < .0f) { return false; }

    out_t = t;

    out_uv.u = cross(v0p, e2).length() / cross(e0, e2).length();
    out_uv.v = cross(e0, v0p).length() / cross(e0, e2).length();

    return true;
}

b8 moller_trumbore(const Ray &ray, const Triangle &tri, b8 cull,
                  f32 &out_t, vec2f &out_uv)
{
    vec3f e0 = tri.V1() - tri.V0();
    vec3f e1 = tri.V2() - tri.V0();

    vec3f pvec = cross(ray.dir, e1);
    f32 det = dot(pvec, e0);

    // If the determinant is negative, the triangle is back-facing
    // If the determinant is close to 0, the ray misses the triangle
    if (cull && det < epsilon) { return false; }

    // If det is close to 0, ray is parallel to triangle
    if (abs(det) < epsilon) { return false; }

    f32 inv_det = 1.f / det;

    vec3f tvec = ray.origin - tri.V0();

    f32 u = dot(tvec, pvec) * inv_det;
    if (u < .0f || u > 1.f) { return false; }

    vec3f qvec = cross(tvec, e0);

    f32 v = dot(ray.dir, qvec) * inv_det;
    if (v < .0f || u + v > 1.f) { return false; }

    f32 t = dot(e1, qvec) * inv_det;

    if (t < epsilon) { return false; }

    out_t = t;
    out_uv.u = u;
    out_uv.v = v;

    return true;
}

b8 watertight(const Ray &ray, const Triangle &tri, b8 cull,
              f32 &out_t, vec2f &out_uv)
{
    // Source:
    // https://jcgt.org/published/0002/01/05/paper.pdf

    // calculate dimension where the ray direction is maximal
    vec3f dir_abs = { abs(ray.dir.x), abs(ray.dir.y), abs(ray.dir.z) };

    i32 kz = (dir_abs.x > dir_abs.y)
           ? (dir_abs.x > dir_abs.z ? 0 : 2)
           : (dir_abs.y > dir_abs.z ? 1 : 2);
    i32 kx = kz + 1; if (kx == 3) { kx = 0; }
    i32 ky = kx + 1; if (ky == 3) { ky = 0; }

    // swap kx and ky to preserve winding direction of triangles
    if (ray.dir[kz] < .0f) { std::swap(kx, ky); }

    // calculate shear constants
    f32 Sx = ray.dir[kx] / ray.dir[kz];
    f32 Sy = ray.dir[ky] / ray.dir[kz];
    f32 Sz = 1.f / ray.dir[kz];

    // calculate vertices relative to ray origin
    vec3f A = tri.V0() - ray.origin;
    vec3f B = tri.V1() - ray.origin;
    vec3f C = tri.V2() - ray.origin;

    // perform shear and scale of vertices
    f32 Ax = A[kx] - Sx * A[kz];
    f32 Ay = A[ky] - Sy * A[kz];
    f32 Bx = B[kx] - Sx * B[kz];
    f32 By = B[ky] - Sy * B[kz];
    f32 Cx = C[kx] - Sx * C[kz];
    f32 Cy = C[ky] - Sy * C[kz];

    // calculate scaled barycentric coordinates
    f32 U = Cx * By - Cy * Bx;
    f32 V = Ax * Cy - Ay * Cx;
    f32 W = Bx * Ay - By * Ax;

    // fall back to test against edges using double precision
    // to avoid gaps near shared edges
    if (U == .0f || V == .0f || W == .0f) {
        f64 CxBy = static_cast<f64>(Cx) * static_cast<f64>(By);
        f64 CyBx = static_cast<f64>(Cy) * static_cast<f64>(Bx);
        U = static_cast<f32>(CxBy - CyBx);

        f64 AxCy = static_cast<f64>(Ax) * static_cast<f64>(Cy);
        f64 AyCx = static_cast<f64>(Ay) * static_cast<f64>(Cx);
        V = static_cast<f32>(AxCy - AyCx);

        f64 BxAy = static_cast<f64>(Bx) * static_cast<f64>(Ay);
        f64 ByAx = static_cast<f64>(By) * static_cast<f64>(Ax);
        W = static_cast<f32>(BxAy - ByAx);
    }

    // perform edge tests

    // backface-culling
    // if (U < .0f || V < .0f || W < .0f) { return false; }

    if ((U < .0f || V < .0f || W < .0f) &&
        (U > .0f || V > .0f || W > .0f)) {
        return false;
    }

    // calculate determinant
    f32 det = U + V + W;
    if (det == .0f) { return false; }

    // calculate scaled z-coordinates of vertices
    // and use them to calcualte hit distance
    f32 Az = Sz * A[kz];
    f32 Bz = Sz * B[kz];
    f32 Cz = Sz * C[kz];
    f32 T = U * Az + V * Bz + W * Cz;

    // backface-culling
    // if (T < .0f || T > t * det) { return false; }

    f32 rcp_det = 1.f / det;
    f32 t = T * rcp_det;
    // not what original paper did here, but I don't have xorf
    if (t <= 1e-24f) { return false; }

    // normalize outputs
    out_uv.u = V * rcp_det;
    out_uv.v = W * rcp_det;
    out_t    = t;

    return true;
}

b8 test_intersect(const Ray &ray, const Triangle &tri, b8 cull,
                  f32 &out_t, vec2f &out_uv)
{
    // return pineda(ray, tri, cull, out_t, out_uv);
    return moller_trumbore(ray, tri, cull, out_t, out_uv);
    // return watertight(ray, tri, cull, out_t, out_uv);
}


} // crt
