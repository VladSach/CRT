#include "core/Application.h"

int main()
{
    crt::App app;
    app.init();

    // app.load_scene("scenes/hw9/scene0.crtscene");
    // app.load_scene("scenes/hw9/scene1.crtscene");
    // app.load_scene("scenes/hw9/scene2.crtscene");
    // app.load_scene("scenes/hw9/scene3.crtscene");
    // app.load_scene("scenes/hw9/scene4.crtscene");
    app.load_scene("scenes/hw9/scene5.crtscene");

    app.run();

    app.deinit();

    return 0;
}
