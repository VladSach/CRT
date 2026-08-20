#include "core/Application.h"

int main(int argc, char* argv[])
{
    crt::App app;
    app.init();

    const char *path = argc > 1 ? argv[1] : "scenes/hw14/scene0.crtscene";
    u32 frame_cnt    = argc > 2 ? atoi(argv[2]) : 1;

    app.load_scene(path);

    app.run(frame_cnt);

    app.deinit();

    return 0;
}
