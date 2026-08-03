#include "filesystem.h"
#include "renderer/renderer.h"
#include "renderer/object/Camera.h"

// Output image settings
static constexpr u32 img_width = 800;
static constexpr u32 img_height = 600;
static constexpr const char * const filename = "result/frame";
static constexpr u32 frame_cnt = 72;

int main()
{
    // TODO: move the main loop and serialization to it's own separate system

    crt::init(img_width, img_height);

    crt::Camera camera;
    camera.set_world_offset({ 0.f, 0.f, -1.f });

    crt::DrawContext world;

    // Task 1
    // camera.pan(30.f);

    // Task 2
    crt::Mesh task2 = {
        {
            { -1.75f, -1.75f, -3.f },
            {  1.75f, -1.75f, -3.f },
            {   .0f,   1.75f, -3.f },
        },
        { 0, 1, 2 }
    };
    // world.objects.push_back({ task2, { 1.f, 1.f, 1.f } });
    // camera.set_world_offset({ -1.f, 1.f, 0.f });

    // Task 3-5
    crt::Mesh hexagon = {
        {
            {   .0f,   .0f,   -3.f },
            {   .0f,  1.75f,  -3.f },
            {  1.51f,  .87f,  -3.f },
            {  1.51f, -.87f,  -3.f },
            {   .0f,  -1.75f, -3.f },
            { -1.51f, -.87f,  -3.f },
            { -1.51f,  .87f,  -3.f }
        },
        {
            0, 2, 1,
            0, 3, 2,
            0, 4, 3,
            0, 5, 4,
            0, 6, 5,
            0, 1, 6
        }
    };
    world.objects.push_back({ hexagon, { 1.f, 1.f, 1.f } });
    constexpr f32 move_goal = 7.f;
    constexpr f32 rotation_goal = 360.f;

    char fname[256];
    crt::Image ppm("Canvas", img_width, img_height);

    for (u32 frame = 0; frame < frame_cnt; ++frame) {
        f32 dt = 1.f / static_cast<f32>(frame_cnt);

        camera.dolly(move_goal * dt);
        camera.roll(rotation_goal * dt);
        crt::update_frame_data(camera.position(), camera.rotation());

        world.objects.at(0).color -= dt;

        crt::render(ppm, world);

        std::snprintf(fname, sizeof(fname), "%s_%04u.ppm", filename, frame);
        crt::serialize(ppm, fname);
    }

    crt::deinit();

    return 0;
}
