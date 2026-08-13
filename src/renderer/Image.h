#ifndef CRT_IMAGE_H
#define CRT_IMAGE_H

#include "math/vec3f.h"
#include "utility/assert.h"

namespace crt {

// RGB Image
class Image {
public:
    enum class Type {
        PPM = 0,
        PFM,
        TEXTURE,

        MAX_IMAGE_TYPE
    };

    Image(Type type, u32 w, u32 h, const char * const file)
        : type_(type), width_(w), height_(h), name_(file)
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

    constexpr u64 byte_size() const { return sizeof(vec3f) * width_ * height_; }

public:
    constexpr Type type() const { return type_; }
    constexpr u32 width() const { return width_; }
    constexpr u32 height() const { return height_; }
    constexpr u32 max_cc() const { return max_color_component_; }
    constexpr const char * const name() const { return name_; }

private:
    const char * const name_ = "NO NAME";

    Type type_ = Type::MAX_IMAGE_TYPE;

    u32 width_ = 0;
    u32 height_ = 0;
    u32 max_color_component_ = 255;

    vec3f *buffer_ = nullptr;
};

} // crt

#endif // CRT_IMAGE_H
