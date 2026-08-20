#include "Application.h"

#include "renderer/renderer.h"
#include "utility/serialize.h"

namespace crt {

void App::init()
{
    u8 debug_mode = 0;
    // debug_mode |= static_cast<u8>(DebugMode::UV);
    // debug_mode |= static_cast<u8>(DebugMode::DEPTH);
    // debug_mode |= static_cast<u8>(DebugMode::NORMAL);
    renderer::set_debug(debug_mode);
}

void App::deinit()
{
    renderer::deinit();
}

void App::load_scene(const char *path)
{
    scene_.parse_json(path);

    renderer::init(
        scene_.settings().size[0],
        scene_.settings().size[1],
        scene_.settings().bg_color,
        scene_.settings().bucket_size
    );
}

void App::run(u32 frame_cnt)
{
    char fname[256];

    Image ppm = {
        static_cast<u32>(scene_.settings().size[0]),
        static_cast<u32>(scene_.settings().size[1]),
        "Canvas"
    };

    constexpr f32 move_goal = -19.f;
    constexpr f32 rotation_goal = 180.f;

    f32 dt = 1.f / static_cast<f32>(frame_cnt <= 1 ? 1.f : frame_cnt - 1);

    for (u32 frame = 0; frame < frame_cnt; ++frame) {
        if (frame != 0) {
            scene_.camera().add_world_offset({ .0f, move_goal * dt, .0f });
            scene_.camera().roll(rotation_goal * dt);
        }

        renderer::update_frame_data(
            scene_.camera().position(),
            scene_.camera().rotation(),
            scene_.ctx()
        );

        renderer::render(ppm);

        std::snprintf(fname, sizeof(fname), "%s_%04u.ppm", filename, frame);
        serialize(ppm, fname);
    }
}

} // crt
