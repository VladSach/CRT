#include "Application.h"

#include "renderer/renderer.h"
#include "utility/serialize.h"

#include <chrono>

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

void App::run()
{
    char fname[256];

    Image ppm = {
        static_cast<u32>(scene_.settings().size[0]),
        static_cast<u32>(scene_.settings().size[1]),
        "Canvas"
    };

    for (u32 frame = 0; frame < frame_cnt; ++frame) {
        // f32 dt = 1.f / static_cast<f32>(frame_cnt);

        renderer::update_frame_data(
            scene_.camera().position(),
            scene_.camera().rotation(),
            scene_.ctx()
        );

        auto t0 = std::chrono::steady_clock::now();

        renderer::render(ppm);

        auto t1 = std::chrono::steady_clock::now();

        f64 us = std::chrono::duration<f64, std::micro>(t1 - t0).count();

        std::cout << "Execution time: " << us / 1'000'000.f << " seconds" << '\n';

        std::snprintf(fname, sizeof(fname), "%s_%04u.ppm", filename, frame);
        serialize(ppm, fname);
    }
}

} // crt
