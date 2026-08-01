#include "filesystem.h"
#include "renderer/renderer.h"

// Output image settings
static constexpr u32 img_width = 1920;
static constexpr u32 img_height = 1080;
static constexpr const char * const filename = "output.ppm";

int main()
{
    crt::Image ppm("Canvas", img_width, img_height);
    crt::init(img_width, img_height);

    crt::render(ppm);

    crt::serialize(ppm, filename);
    crt::deinit();

    return 0;
}
