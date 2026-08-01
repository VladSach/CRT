#ifndef CRT_MATH_UTILS_H
#define CRT_MATH_UTILS_H

#include <cmath>

namespace crt {

template <typename T>
constexpr T clamp(const T &n, const T &lower, const T &upper)
{
    return (n <= lower ? lower : n <= upper ? n : upper);
}

template <typename T>
constexpr T sqrt(const T &val)
{
    return std::sqrt(val);
}

template <typename T>
constexpr int sign(const T &val)
{
    return (T(0) < val) - (val < T(0));
}

template<typename T>
constexpr const T& max(const T &a, const T &b)
{
    return (a > b) ? a : b;
}

template<typename T>
constexpr const T& min(const T &a, const T &b)
{
    return (a < b) ? a : b;
}

template <typename T>
constexpr T floor(const T &val) {
    // TODO: add check if val is floating point value

    long long i = static_cast<long long>(val);

    if (val < T(0) && (T)i != val) { i -= 1; }

    return static_cast<T>(i);
}

template<typename T>
constexpr T fract(const T &val)
{
    return val - floor(val);
}

}

#endif // CRT_MATH_UTILS_H
