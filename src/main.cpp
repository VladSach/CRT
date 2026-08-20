#include "core/Application.h"

int main()
{
    crt::App app;
    app.init();

    // app.load_scene("scenes/hw14/scene0.crtscene");
    app.load_scene("scenes/hw14/scene1.crtscene");

    app.run();

    app.deinit();

    return 0;
}
