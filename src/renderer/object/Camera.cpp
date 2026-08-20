#include "Camera.h"

#include <cmath>

namespace crt {

void Camera::set_world_offset(const vec3f &offset)
{
    position_ = offset;
}

void Camera::add_world_offset(const vec3f &offset)
{
    position_ += offset;
}

void Camera::add_relative_offset(const vec3f &offset)
{
    position_ += offset.x * right() + offset.y * top() + offset.z * forward();
}

void Camera::set_world_angles(const vec3f &angles)
{
    vec3f rads = angles * degree2rad;

    rotation_ =             from_axis_angle({ 0.f, 0.f, 1.f }, rads.x);
    rotation_ = rotation_ * from_axis_angle({ 1.f, 0.f, 0.f }, rads.y);
    rotation_ = rotation_ * from_axis_angle({ 0.f, 1.f, 0.f }, rads.z);
}

void Camera::add_world_angles(const vec3f &angles)
{
    vec3f rads = angles * degree2rad;

    rotation_ = rotation_ * from_axis_angle({ 0.f, 1.f, 0.f }, rads.x);
    rotation_ = rotation_ * from_axis_angle({ 1.f, 0.f, 0.f }, rads.y);
    rotation_ = rotation_ * from_axis_angle({ 0.f, 0.f, 1.f }, rads.z);
}

void Camera::add_relative_angles(const vec3f &angles)
{
    vec3f rads = angles * degree2rad;

    rotation_ = rotation_ * from_axis_angle(top(),     rads.x);
    rotation_ = rotation_ * from_axis_angle(right(),   rads.y);
    rotation_ = rotation_ * from_axis_angle(forward(), rads.z);
}

void Camera::set_world_rotation(const mat3f &rotation)
{
    rotation_ = rotation;
}

void Camera::add_world_rotation(const mat3f &rotation)
{
    rotation_ = rotation_ * rotation;
}

void Camera::truck(f32 offset)
{
    position_ += rotation_ * vec3f({ offset, .0f, .0f });
    // OR
    // add_relative_offset({ offset, .0f, .0f });
}

void Camera::pedestal(f32 offset)
{
    position_ += rotation_ * vec3f({ .0f, offset, .0f });
    // add_relative_offset({ .0f, offset, .0f });
}

void Camera::dolly(f32 offset)
{
    position_ += rotation_ * vec3f({ .0f, .0f, offset });
    // add_relative_offset({ .0f, .0f, offset });
}

void Camera::tilt(f32 angle)
{
    f32 rad = angle * degree2rad;
    mat3f rotation_around_x = {
        1.f, 0.f,       0.f,
        0.f, cos(rad),  sin(rad),
        0.f, -sin(rad), cos(rad),
    };
    rotation_ = rotation_ * rotation_around_x;
    // OR
    // add_relative_angles({ angles, .0f, .0f })
}

void Camera::pan(f32 angle)
{
    f32 rad = angle * degree2rad;
    mat3f rotation_around_y = {
        cos(rad), 0.f, -sin(rad),
        0.f,      1.f, 0.f,
        sin(rad), 0.f, cos(rad),
    };
    rotation_ = rotation_ * rotation_around_y;
    // add_relative_angles({ .0f, angles, .0f })

}

void Camera::roll(f32 angle)
{
    f32 rad = angle * degree2rad;
    mat3f rotation_around_z = {
        cos(rad),  sin(rad), 0.f,
        -sin(rad), cos(rad), 0.f,
        0.f,       0.f,      1.f
    };
    rotation_ = rotation_ * rotation_around_z;
    // add_relative_angles({ .0f, .0f, angles })

}

} // crt
