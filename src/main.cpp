#include "core/Application.h"

#include <chrono>

int main()
{
    crt::App app;
    app.init();

    app.load_scene("scenes/hw13/scene0.crtscene");

    auto t0 = std::chrono::steady_clock::now();

    app.run();

    auto t1 = std::chrono::steady_clock::now();

    f64 us = std::chrono::duration<f64, std::micro>(t1 - t0).count();

    std::cout << "Execution time: " << us / 1'000'000.f << " seconds" << '\n';

    app.deinit();

    return 0;
}
