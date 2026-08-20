#ifndef CRT_APPLICATION_H
#define CRT_APPLICATION_H

#include "core/Scene.h"

namespace crt {

class App {
public:
    void init();
    void deinit();

    void run(u32 frame_cnt);

    void load_scene(const char *path);

private:
    Scene scene_;

    static constexpr const char * const filename = "result/frame";
};

} // crt

#endif // CRT_APPLICATION_H
