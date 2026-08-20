#ifndef CRT_RENDERER_H
#define CRT_RENDERER_H

#include "DrawContext.h"
#include "math/crtmath.h"
#include "resource/Image.h"

namespace crt::renderer {

void init(f32 width, f32 height, const vec3f &background, u32 bucket_size);
void deinit();

void render(Image &canvas);
void update_frame_data(
    const vec3f &cam_position,
    const mat3f &cam_rotation,
    const DrawContext &world);

// Accepts bitfield with only one mode
// if multiple modes are on, only the first one will be rendered
void set_debug(u8 mode);

} // crt::renderer

#endif // CRT_RENDERER_H
