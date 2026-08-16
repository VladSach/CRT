#include "serialize.h"

#include <algorithm>

namespace crt {

void serialize_ppm(const Image &img, const char * const filename);

void serialize(const Image &img, const char * const filename)
{
    std::string path(filename);
    u64 dot_pos = path.find_last_of('.');
    std::string ext = path.substr(dot_pos);
    std::transform(
        ext.begin(), ext.end(), ext.begin(),
        [](u8 c){ return static_cast<u8>(std::tolower(c)); }
    );

    if (ext == ".ppm") {
        serialize_ppm(img, filename);
    } else {
        ALWAYS_ASSERT(0, "Unknown file extension:", ext);
    }
}

void serialize_ppm(const Image &img, const char * const filename)
{
    std::string ppm = {};

    // Header
    ppm = "P3\n"
        + std::to_string(img.width())  + ' '
        + std::to_string(img.height()) + '\n'
        + std::to_string(img.max_cc()) + '\n';

    for (u32 i = 0; i < img.height(); ++i) {
        for (u32 j = 0; j < img.width(); ++j) {
            ppm += to_string(img.get_pixel(j, i)) + '\t';
        }
        ppm += '\n';
    }

    write_file(filename, ppm.data(), static_cast<u32>(ppm.size()));
}

} // crt
