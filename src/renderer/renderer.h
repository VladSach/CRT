#ifndef CRT_RENDERER_H
#define CRT_RENDERER_H

#include "Image.h"
#include "DrawContext.h"
#include "math/crtmath.h"

namespace crt::renderer {


void init(f32 width, f32 height, const vec3f &background_color);
void deinit();

void render(Image &canvas);
void update_frame_data(
    const vec3f &cam_position,
    const mat3f &cam_rotation,
    const DrawContext &world);

enum class DebugMode : u8 {
    UV     = 1 << 1,
    DEPTH  = 1 << 2,
    NORMAL = 1 << 3,
};

void set_debug(u8 mode);

} // crt::renderer

#endif // CRT_RENDERER_H
