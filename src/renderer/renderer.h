#ifndef CRT_RENDERER_H
#define CRT_RENDERER_H

#include "Image.h"

namespace crt {

void init(u32 width, u32 height);
void deinit();

void render(Image &canvas);

} // crt

#endif // CRT_RENDERER_H
