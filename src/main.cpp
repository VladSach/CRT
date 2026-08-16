#include "core/Application.h"

int main()
{
    crt::App app;
    app.init();

    // app.load_scene("scenes/hw12/scene0.crtscene");
    // app.load_scene("scenes/hw12/scene1.crtscene");
    // app.load_scene("scenes/hw12/scene2.crtscene");
    // app.load_scene("scenes/hw12/scene3.crtscene");
    app.load_scene("scenes/hw12/scene4.crtscene");

    app.run();

    app.deinit();

    return 0;
}
