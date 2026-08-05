#ifndef CRT_IMAGE_H
#define CRT_IMAGE_H

#include "math/vec3f.h"

#include "core/filesystem.h"
#include "utility/to_string.h"

namespace crt {

struct Image {
    const char * const filename = "NO NAME";

    u32 width, height;
    u32 max_color_component = 255;
    vec3f *buffer = nullptr; // R G B

    Image (const char * const file, u32 w, u32 h)
        : filename(file), width(w), height(h)
    {
        buffer = reinterpret_cast<vec3f*>(malloc(w * h * sizeof(vec3f)));
    }

    ~Image ()
    {
        free(buffer);
        buffer = nullptr;
    }
};

// TODO: move to a different place
inline void serialize(const Image &img, const char *filename)
{
    std::string ppm = {};

    // Header
    ppm = "P3\n" +
        std::to_string(img.width) + ' ' +
        std::to_string(img.height) + '\n' +
        std::to_string(img.max_color_component) + '\n';

    // std::fwrite(header.data(), sizeof(char), header.size(), f);

    for (u32 i = 0; i < img.height; ++i) {
        for (u32 j = 0; j < img.width; ++j) {
            const std::string pixel =
                to_string(img.buffer[i * img.width + j]) + "\t";

            ppm += pixel;
            // fwrite(pixel.data(), sizeof(char), pixel.size(), f);
        }
        ppm += '\n';
        // fwrite("\n", sizeof(char), 1, f);
    }

    write_file(filename, ppm.data(), static_cast<u32>(ppm.size()));
}

} // crt

#endif // CRT_IMAGE_H
