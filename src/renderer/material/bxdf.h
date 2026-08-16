#ifndef CRT_BXDF_H
#define CRT_BXDF_H

#include "math/crtmath.h"
#include "utility/types.h"

namespace crt {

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
constexpr vec3f refract(const vec3f &incident, const vec3f &norm, f32 ratio)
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

} // crt

#endif // CRT_BXDF_H
