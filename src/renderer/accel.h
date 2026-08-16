#ifndef CRT_ACCELERATION_H
#define CRT_ACCELERATION_H

#include "renderer/types.h"
#include "DrawContext.h"

namespace crt {

// TODO: an actual acceleration structure
void set_accel(const std::vector<RenderObject> &objects);

HitInfo traversal_loop(const Ray &ray, RayPayload &payload);

} // crt

#endif // CRT_ACCELERATION_H
