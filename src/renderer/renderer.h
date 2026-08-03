#ifndef CRT_RENDERER_H
#define CRT_RENDERER_H

#include "Image.h"
#include "DrawContext.h"
#include "math/crtmath.h"

namespace crt {

void init(u32 width, u32 height);
void deinit();

void render(Image &canvas, const DrawContext &world);
void update_frame_data(const vec3f &cam_position, const mat3f &cam_rotation);

} // crt

#endif // CRT_RENDERER_H
