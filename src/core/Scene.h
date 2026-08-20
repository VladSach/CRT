#ifndef CRT_SCENE_H
#define CRT_SCENE_H

#include "math/vec2f.h"
#include "math/vec3f.h"
#include "renderer/DrawContext.h"
#include "renderer/object/Camera.h"

namespace crt {

class Scene {
public:
    struct Settings {
        vec3f bg_color = { .0f, .0f, .0f };
        vec2f size = { 800, 600 };
        u32 bucket_size = 0;
    };

public:
    void parse_json(const char *path);
    void prepare_ctx();

public:
    constexpr Camera& camera() { return camera_; }

    constexpr const Settings& settings() const { return settings_; }
    constexpr const Camera& camera() const { return camera_; }
    constexpr const DrawContext& ctx() const { return world_; }

private:
    Settings settings_;
    Camera camera_;

    std::vector<Image> images_;
    std::vector<Texture> textures_;
    std::vector<Material> materials_;
    std::vector<Mesh> meshes_;

    DrawContext world_;
};

} // crt

#endif // CRT_SCENE_H
