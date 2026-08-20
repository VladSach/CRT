#ifndef CRT_POSTPROCESS_H
#define CRT_POSTPROCESS_H

#include "math/crtmath.h"

namespace crt {

constexpr vec3f aces_hdr_to_ldr(vec3f hdr)
{
    mat3f m1 = {
        .59719f, .07600f, .02840f,
        .35458f, .90834f, .13383f,
        .04823f, .01566f, .83777f
    };
    mat3f m2 = {
        1.60475f, -.10208f, -.00327f,
        -.53108f, 1.10813f, -.07276f,
        -.07367f, -.00605f, 1.07602f
    };

    vec3f v = m1 * hdr;
    vec3f a = v
            * (v + vec3f(.0245786f, .0245786f, .0245786f))
            - vec3f(.000090537f, .000090537f, .000090537f);

    vec3f b = v
            * (vec3f(.983729f,  .983729f,  .983729f) * v
            +  vec3f(.4329510f, .4329510f, .4329510f))
            +  vec3f(.238081f,  .238081f,  .238081f);

    vec3f ldr = m2 * vec3f(a.x / b.x, a.y / b.y, a.z / b.z);

    // saturate
    ldr = clamp(ldr, .0f, 1.f);

    return ldr;
};

// The most important step @TM
constexpr vec3f postprocess(const vec3f &pixel)
{
    vec3f out = {};

    // auto adjust_exposure = [](vec3f color, f32 EV100) {
    //     f32 l_max = (78.f / (.65f * 100.f)) * pow(2.f, EV100);
    //     return color * (1.f / l_max);
    // };

    auto correct_gamma = [](vec3f color, f32 gamma) -> vec3f {
        f32 inv_gamma = 1.f / gamma;
        return {
            pow(color.x, inv_gamma),
            pow(color.y, inv_gamma),
            pow(color.z, inv_gamma),
        };
    };

    constexpr f32 exposure_ev = -1.f;
    out = pixel * pow(2.f, exposure_ev);
    out = aces_hdr_to_ldr(out);
    out = correct_gamma(out, 2.2f);

    return out;
}

} // crt

#endif // CRT_POSTPROCESS_H
