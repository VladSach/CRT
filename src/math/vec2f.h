#ifndef CRT_VEC2F_H
#define CRT_VEC2F_H

#include "math/utils.h"
#include "utility/types.h"

namespace crt {

#pragma warning(disable : 4201)
struct vec2f {
    union {
        struct { f32 x, y; };
        struct { f32 u, v; };
        f32 n[2];
    };

    constexpr vec2f() : x(0), y(0) {}
    constexpr vec2f(f32 w) : x(w), y(w) {}
    constexpr vec2f(f32 x, f32 y) : x(x), y(y) {}
    constexpr vec2f(f32 arr[2]) : x(arr[0]), y(arr[1]) {}
    constexpr vec2f(const f32 arr[2]) : x(arr[0]), y(arr[1]) {}

    constexpr f32& operator [](u32 i) { return n[i]; }
    constexpr const f32& operator [](u32 i) const { return n[i]; }

    inline f32 length() const
    {
        return crt::sqrt(x*x + y*y);
    }

    constexpr vec2f operator-() const
    {
        return vec2f(-x, -y);
    }

    constexpr vec2f& operator =(const vec2f &other)
    {
        this->x = other.x;
        this->y = other.y;
        return *this;
    }

    constexpr vec2f& operator +=(const vec2f &other)
    {
        x += other.x;
        y += other.y;
        return *this;
    }

    constexpr vec2f& operator -=(const vec2f &other)
    {
        x -= other.x;
        y -= other.y;
        return *this;
    }

    constexpr vec2f& operator *=(f32 s)
    {
        x *= s;
        y *= s;
        return *this;
    }

    constexpr vec2f& operator /=(f32 s)
    {
        s = 1.f / s;
        x *= s;
        y *= s;
        return *this;
    }

    constexpr b8 operator ==(const vec2f &other) const
    {
        return this->x == other.x && this->y == other.y;
    }

    constexpr b8 operator !=(const vec2f &other) const
    {
        return !(*this == other);
    }
};
#pragma warning(default : 4201)

constexpr vec2f operator +(const vec2f &u, const vec2f &v)
{
    return vec2f(u.x + v.x, u.y + v.y);
}

constexpr vec2f operator -(const vec2f &u, const vec2f &v)
{
    return vec2f(u.x - v.x, u.y - v.y);
}

constexpr vec2f operator *(const vec2f &u, const vec2f &v)
{
    return vec2f(u.x * v.x, u.y * v.y);
}

constexpr vec2f operator *(const vec2f &u, f32 s)
{
    return vec2f(u.x * s, u.y * s);
}

constexpr vec2f operator *(f32 s, const vec2f &u)
{
    return u * s;
}

constexpr vec2f operator /(const vec2f &u, f32 s)
{
    s = 1.f / s;
    return vec2f(u.x * s, u.y * s);
}

inline vec2f normalize(const vec2f &v)
{
    constexpr f32 epsilon = 1e-6f;

    const f32 length = v.length();
    if (length <= epsilon) { return vec2f(0.f); }

    return v / length;
}

constexpr f32 dot(const vec2f &u, const vec2f &v)
{
    return u.x * v.x + u.y * v.y;
}

constexpr vec2f clamp(const vec2f &v, f32 lower, f32 upper)
{
    f32 x = (v.x > upper) ? upper : (v.x < lower) ? lower : v.x;
    f32 y = (v.y > upper) ? upper : (v.y < lower) ? lower : v.y;

    return vec2f(x, y);
}

constexpr vec2f floor(const vec2f &v)
{
    return { floor(v.x), floor(v.y) };
}

constexpr vec2f fract(const vec2f &v)
{
    return { fract(v.x), fract(v.y) };
}

}

#endif // CRT_VEC2F_H
