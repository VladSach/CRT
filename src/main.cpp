#include "core/Application.h"

int main()
{
    crt::App app;
    app.init();

    // app.load_scene("scenes/hw9/scene3.crtscene");
    // app.load_scene("scenes/hw11/scene0.crtscene");
    // app.load_scene("scenes/hw11/scene1.crtscene");
    // app.load_scene("scenes/hw11/scene2.crtscene");
    // app.load_scene("scenes/hw11/scene3.crtscene");
    // app.load_scene("scenes/hw11/scene4.crtscene");
    app.load_scene("scenes/hw11/scene5.crtscene");
    // app.load_scene("scenes/hw11/scene6.crtscene");
    // app.load_scene("scenes/hw11/scene7.crtscene");
    // app.load_scene("scenes/hw11/scene8.crtscene");

    app.run();

    app.deinit();

    return 0;
}
