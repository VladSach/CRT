#ifndef CRT_VEC3F_H
#define CRT_VEC3F_H

#include "math/utils.h"
#include "utility/types.h"

namespace crt {

#pragma warning(disable : 4201)
struct vec3f {
    union {
        struct { f32 x, y, z; };
        struct { f32 r, g, b; };
        f32 n[3];
    };

    constexpr vec3f() : x(0), y(0), z(0) {}
    constexpr vec3f(f32 w) : x(w), y(w), z(w) {}
    constexpr vec3f(f32 x, f32 y, f32 z) : x(x), y(y), z(z) {}
    constexpr vec3f(f32 arr[3]) : x(arr[0]), y(arr[1]), z(arr[2]) {}

    constexpr f32& operator [](u32 i) { return n[i]; }
    constexpr const f32& operator [](u32 i) const { return n[i]; }

    inline f32 length() const
    {
        return crt::sqrt(x*x + y*y + z*z);
    }

    constexpr f32 lengthsq() const
    {
        return (x*x + y*y + z*z);
    }

    constexpr vec3f operator-() const
    {
        return vec3f(-x, -y, -z);
    }

    constexpr vec3f& operator =(const vec3f &other)
    {
        this->x = other.x;
        this->y = other.y;
        this->z = other.z;
        return *this;
    }

    constexpr vec3f& operator +=(const vec3f &other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    constexpr vec3f& operator -=(const vec3f &other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    constexpr vec3f& operator *=(f32 s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    constexpr vec3f& operator /=(f32 s)
    {
        s = 1.f / s;
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    constexpr b8 operator ==(const vec3f &other) const
    {
        return (
            this->x == other.x &&
            this->y == other.y &&
            this->z == other.z
        );
    }

    constexpr b8 operator !=(const vec3f &other) const
    {
        return !(*this == other);
    }
};
#pragma warning(default : 4201)

constexpr vec3f operator +(const vec3f &u, const vec3f &v)
{
    return vec3f(u.x + v.x, u.y + v.y, u.z + v.z);
}

constexpr vec3f operator -(const vec3f &u, const vec3f &v)
{
    return vec3f(u.x - v.x, u.y - v.y, u.z - v.z);
}

constexpr vec3f operator *(const vec3f &u, const vec3f &v)
{
    return vec3f(u.x * v.x, u.y * v.y, u.z * v.z);
}

constexpr vec3f operator *(const vec3f &u, f32 s)
{
    return vec3f(u.x * s, u.y * s, u.z * s);
}

constexpr vec3f operator *(f32 s, const vec3f &u)
{
    return u * s;
}

constexpr vec3f operator /(const vec3f &u, f32 s)
{
    s = 1.f / s;
    return vec3f(u.x * s, u.y * s, u.z * s);
}

inline vec3f normalize(const vec3f &v)
{
    constexpr f32 epsilon = 1e-6f;

    const f32 length = v.length();
    if (length <= epsilon) { return vec3f(0.f); }

    return v / length;
}

constexpr f32 dot(const vec3f &u, const vec3f &v)
{
    return u.x * v.x + u.y * v.y + u.z * v.z;
}

constexpr vec3f cross(const vec3f &u, const vec3f &v)
{
    return vec3f(u.y * v.z - u.z * v.y,
                 u.z * v.x - u.x * v.z,
                 u.x * v.y - u.y * v.x);
}

constexpr vec3f clamp(const vec3f &v, f32 lower, f32 upper)
{
    f32 x = (v.x > upper) ? upper : (v.x < lower) ? lower : v.x;
    f32 y = (v.y > upper) ? upper : (v.y < lower) ? lower : v.y;
    f32 z = (v.z > upper) ? upper : (v.z < lower) ? lower : v.z;

    return vec3f(x, y, z);
}

constexpr vec3f floor(const vec3f &v)
{
    return { floor(v.x), floor(v.y), floor(v.z) };
}

constexpr vec3f fract(const vec3f &v)
{
    return { fract(v.x), fract(v.y), fract(v.z) };
}

}

#endif // CRT_VEC3F_H
