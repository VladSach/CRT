#ifndef CRT_SHADING_H
#define CRT_SHADING_H

#include "renderer/types.h"
#include "renderer/DrawContext.h"

namespace crt {

void shade_diffuse(const std::vector<RenderLight> &lights,
                   RayPayload &payload, const HitInfo &hit);
void shade_reflective(const Ray &ray, RayPayload &payload, const HitInfo &hit);
void shade_refractive(const Ray &ray, RayPayload &payload, const HitInfo &hit);

} // crt

#endif // CRT_SHADING_H
