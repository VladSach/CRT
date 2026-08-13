#include "serialize.h"

namespace crt {

void serialize_ppm(const Image &img, const char * const filename);

void serialize(const Image &img, const char * const filename)
{
    switch (img.type()) {
    case Image::Type::PPM: {
        serialize_ppm(img, filename);
    } break;

    default: {
        // LOG_WARN("Serialization for",
        //         to_string(img.type()), "is not yet implemented");
    }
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
