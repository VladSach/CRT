#ifndef CRT_IMAGE_H
#define CRT_IMAGE_H

#include "math/vec3f.h"
#include "utility/assert.h"

namespace crt {

// RGB Image
class Image {
public:
    Image(u32 w, u32 h, const char * const name)
        : width_(w), height_(h), name_(name)
    {
        buffer_ = reinterpret_cast<vec3f*>(malloc(byte_size()));
        ALWAYS_ASSERT(buffer_, "Failed to allocate image buffer");
    }

    ~Image()
    {
        free(buffer_);
        buffer_ = nullptr;
    }

    constexpr void set_pixel(u32 x, u32 y, const vec3f &value)
    {
        ALWAYS_ASSERT(x < width_ && y < height_, "Out of bounds");
        buffer_[x + y * width_] = value;
    }

    constexpr vec3f get_pixel(u32 x, u32 y) const
    {
        ALWAYS_ASSERT(x < width_ && y < height_, "Out of bounds");
        return buffer_[x + y * width_];
    }

    void copy(u8 *buffer, i32 channels)
    {
        for (u32 i = 0; i < width_; ++i) {
            for (u32 j = 0; j < height_; ++j) {
                u8 *component = buffer + (j * width_ + i) * channels;
                vec3f pixel = {
                    static_cast<f32>(component[0]),
                    static_cast<f32>(component[1]),
                    static_cast<f32>(component[2])
                };
                set_pixel(i, j, pixel / static_cast<f32>(max_color_component_));
            }
        }
    }

    constexpr u64 byte_size() const { return sizeof(vec3f) * width_ * height_; }

public:
    constexpr u32 width() const { return width_; }
    constexpr u32 height() const { return height_; }
    constexpr u32 max_cc() const { return max_color_component_; }
    constexpr const char * const name() const { return name_; }

private:
    const char * const name_ = "NO NAME";

    u32 width_ = 0;
    u32 height_ = 0;
    u32 max_color_component_ = 255;

    vec3f *buffer_ = nullptr;
};

} // crt

#endif // CRT_IMAGE_H
