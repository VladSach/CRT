#ifndef HK_CAMERA_H
#define HK_CAMERA_H

#include "utility/types.h"
#include "math/crtmath.h"

namespace crt {

class Camera {
public:
    void set_world_offset(const vec3f &offset);
    void add_world_offset(const vec3f &offset);
    void add_relative_offset(const vec3f &offset);

    // Expect angls in degrees
    void set_world_angles(const vec3f &angles);
    void add_world_angles(const vec3f &angles);
    void add_relative_angles(const vec3f &angles);

    void set_world_rotation(const mat3f &rotation);
    void add_world_rotation(const mat3f &rotation);

    // Camera animations
    void truck(f32 offset);
    void pedestal(f32 offset);
    void dolly(f32 offset);

    void tilt(f32 angle);
    void pan(f32 angle);
    void roll(f32 angle);

public:
    constexpr vec3f right()    const { return rotation_.get_row_as_vec3(0); }
    constexpr vec3f top()      const { return rotation_.get_row_as_vec3(1); }
    constexpr vec3f forward()  const { return rotation_.get_row_as_vec3(2); }

    constexpr vec3f position() const { return position_; }
    constexpr mat3f rotation() const { return rotation_; }

private:
    vec3f position_ = { .0f, .0f, .0f };
    mat3f rotation_ = mat3f::identity();
};

}

#endif // HK_CAMERA_H
