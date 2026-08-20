#include "Scene.h"

#include "filesystem.h"
#include "utility/assert.h"
#include "utility/to_string.h"
#include "renderer/primitive/Triangle.h"

// To silence warnings
// https://github.com/Tencent/rapidjson/issues/1131
#define RAPIDJSON_NOMEMBERITERATORCLASS
#include "rapidjson/document.h"
#include "rapidjson/error/en.h"

#define STB_IMAGE_IMPLEMENTATION
#include "vendor/stb/stb_image.h"

namespace crt {

Box compute_triangle_aabb(const Triangle &tri)
{
    Box box;
    box.expand(tri.V0());
    box.expand(tri.V1());
    box.expand(tri.V2());
    return box;
}

Box compute_object_aabb(const RenderObject &object)
{
    Box box;
    for (u32 i = 0; i < object.mesh.indices.size(); i += 3) {
        Triangle tri = {
            object.mesh.vertices[object.mesh.indices[i]],
            object.mesh.vertices[object.mesh.indices[i + 1]],
            object.mesh.vertices[object.mesh.indices[i + 2]],
        };
        box.merge(compute_triangle_aabb(tri));
    }
    return box;
}

void Scene::prepare_ctx()
{
    Box scene_bounds;
    for (auto &object : world_.objects) {
        object.aabb = compute_object_aabb(object);
        scene_bounds.merge(object.aabb);
    }
    world_.bounds = scene_bounds;
}

f32 parse(const rapidjson::Value &obj, const char *key, f32 fallback)
{
    if (obj.HasMember(key) && obj[key].IsNumber()) {
        return obj[key].GetFloat();
    }
    // LOG_WARN("Couldn't find/parse value", key, "using default");
    return fallback;
}

u32 parse(const rapidjson::Value &obj, const char *key, u32 fallback)
{
    if (obj.HasMember(key) && obj[key].IsNumber()) {
        return obj[key].GetUint();
    }
    // LOG_WARN("Couldn't find/parse value", key, "using default");
    return fallback;
}

b8 parse(const rapidjson::Value &obj, const char *key, b8 fallback)
{
    if (obj.HasMember(key) && obj[key].IsBool()) {
        return obj[key].GetBool();
    }
    // LOG_WARN("Couldn't find/parse value", key, "using default");
    return fallback;
}


void Scene::parse_json(const char *path)
{
    std::vector<char> json;
    read_file(path, json);

    rapidjson::Document doc;
    rapidjson::ParseResult error = doc.Parse(json.data(), json.size());

    ALWAYS_ASSERT(error, "Failed to parse a scene:",
                  rapidjson::GetParseError_En(error.Code()), error.Offset());

    auto parse_vec3f = [](const rapidjson::Value &arr) {
        return vec3f {
            arr[0].GetFloat(),
            arr[1].GetFloat(),
            arr[2].GetFloat()
        };
    };

    auto parse_mat3f = [](const rapidjson::Value &arr) {
        return mat3f {
            arr[0].GetFloat(), arr[1].GetFloat(), arr[2].GetFloat(),
            arr[3].GetFloat(), arr[4].GetFloat(), arr[5].GetFloat(),
            arr[6].GetFloat(), arr[7].GetFloat(), arr[8].GetFloat()
        };
    };

    auto parse_material = [](const rapidjson::Value &value) {
        const char *str = value.GetString();

        constexpr u32 cnt = static_cast<u32>(Material::Type::MAX_MATERIAL_TYPE);
        for (u32 i = 0; i < cnt; ++i) {
            if (!strcmp(str, to_string(static_cast<Material::Type>(i)))) {
                return static_cast<Material::Type>(i);
            }
        }

        // LOG_WARN("Unknown material:", str, "default value is used instead");
        return Material::Type::DIFFUSE;
    };

    auto parse_texture = [](const rapidjson::Value &value) {
        const char *str = value.GetString();

        constexpr u32 cnt = static_cast<u32>(Texture::Type::MAX_TEXTURE_TYPE);
        for (u32 i = 0; i < cnt; ++i) {
            if (!strcmp(str, to_string(static_cast<Texture::Type>(i)))) {
                return static_cast<Texture::Type>(i);
            }
        }

        // LOG_WARN("Unknown texture type:", str, "albedo is used instead");
        return Texture::Type::ALBEDO;
    };

    // Get Settings
    const rapidjson::Value &bg = doc["settings"]["background_color"];
    ALWAYS_ASSERT(bg.IsArray() && bg.Size() == 3);

    const rapidjson::Value &img_settings = doc["settings"]["image_settings"];

    settings_.bg_color = parse_vec3f(bg);
    settings_.size[0] = parse(img_settings, "width", 800.f);
    settings_.size[1] = parse(img_settings, "height", 600.f);
    settings_.bucket_size = (u32)parse(img_settings, "bucket_size", 32.f);

    // Get Camera setup
    const rapidjson::Value &cam_matrix   = doc["camera"]["matrix"];
    const rapidjson::Value &cam_position = doc["camera"]["position"];

    ALWAYS_ASSERT(cam_matrix.IsArray() && cam_matrix.Size() == 9);
    ALWAYS_ASSERT(cam_position.IsArray() && cam_position.Size() == 3);

    camera_.set_world_rotation(parse_mat3f(cam_matrix));
    camera_.set_world_offset(parse_vec3f(cam_position));

    // Get Lights
    const rapidjson::Value &lights = doc["lights"];
    ALWAYS_ASSERT(lights.IsArray());

    for (u32 i = 0; i < lights.Size(); ++i) {
        const rapidjson::Value &light = lights[i];
        world_.lights.push_back({
            parse_vec3f(light["position"]),
            light["intensity"].GetFloat()
        });
    }

    // Get Textures
    const rapidjson::Value &src_textures = doc["textures"];
    ALWAYS_ASSERT(src_textures.IsArray());

    textures_.reserve(src_textures.Size());

    for (u32 i = 0; i < src_textures.Size(); ++i) {
        const rapidjson::Value &src_texture = src_textures[i];

        Texture dst_texture = {};
        dst_texture.name = src_texture["name"].GetString();
        dst_texture.type = parse_texture(src_texture["type"]);

        switch (dst_texture.type) {
        case Texture::Type::ALBEDO: {
            dst_texture.albedo.color = parse_vec3f(src_texture["albedo"]);
        } break;
        case Texture::Type::EDGES: {
            dst_texture.edges.edge_color = parse_vec3f(src_texture["edge_color"]);
            dst_texture.edges.inner_color = parse_vec3f(src_texture["inner_color"]);
            dst_texture.edges.edge_width = src_texture["edge_width"].GetFloat();
        } break;
        case Texture::Type::CHECKER: {
            dst_texture.checker.color_a = parse_vec3f(src_texture["color_A"]);
            dst_texture.checker.color_b = parse_vec3f(src_texture["color_B"]);
            dst_texture.checker.square_size = src_texture["square_size"].GetFloat();
        } break;
        case Texture::Type::BITMAP: {
            std::string p;
            p = find_relative(path, src_texture["file_path"].GetString());

            i32 width, height, channels;
            u8 *buffer = stbi_load(p.c_str(), &width, &height, &channels, 0);
            ALWAYS_ASSERT(buffer, "Failed to read image");

            images_.emplace_back(width, height, p.c_str());

            Image &img = images_.back();
            img.copy(buffer, channels);

            dst_texture.bitmap.image = &img;

            stbi_image_free(buffer);
        } break;
        default: { ALWAYS_ASSERT(0, "Wrong texture type"); }
        }

        textures_.push_back(dst_texture);
    }

    // Get Materials
    const rapidjson::Value &src_mats = doc["materials"];
    ALWAYS_ASSERT(src_mats.IsArray());

    materials_.reserve(src_mats.Size());

    for (u32 i = 0; i < src_mats.Size(); ++i) {
        const rapidjson::Value &src_material = src_mats[i];

        Material dst_material = {};
        dst_material.type = parse_material(src_material["type"]);
        dst_material.is_smooth = src_material["smooth_shading"].GetBool();

        switch (dst_material.type) {
        case Material::Type::REFRACTIVE: {
            dst_material.ior = src_material["ior"].GetFloat();
        } break;
        default:
            for (auto &tex : textures_) {
                if (!strcmp(tex.name, src_material["albedo"].GetString())) {
                    dst_material.texture = &tex;
                }
            }
        }

        materials_.push_back(dst_material);
    }

    // Get Meshes
    const rapidjson::Value &objects = doc["objects"];
    ALWAYS_ASSERT(objects.IsArray());

    for (u32 i = 0; i < objects.Size(); ++i) {
        const rapidjson::Value &src_mesh = objects[i];
        Mesh dst_mesh;

        u32 mat_idx = src_mesh["material_index"].GetUint();

        dst_mesh.vertices.resize(src_mesh["vertices"].Size() / 3);

        for (u32 v = 0; v < src_mesh["vertices"].Size(); v += 3) {
            Vertex &vertex = dst_mesh.vertices[v / 3];

            vertex.pos = {
                src_mesh["vertices"][v].GetFloat(),
                src_mesh["vertices"][v + 1].GetFloat(),
                src_mesh["vertices"][v + 2].GetFloat(),
            };

            vertex.tc =
                (src_mesh.HasMember("uvs") && src_mesh["uvs"].IsObject()) ?
            vec2f {
                src_mesh["uvs"][v].GetFloat(),
                src_mesh["uvs"][v + 1].GetFloat(),
                // we don't render env. maps or volume textures,
                // so no need for third coordinate
                // src_mesh["uvs"][v + 2].GetFloat(),
            } : vec2f { .0f, .0f };
        }

        // Triangulated model
        ALWAYS_ASSERT(src_mesh["triangles"].Size() % 3 == 0);

        dst_mesh.indices.reserve(src_mesh["triangles"].Size());

        for (u32 idx = 0; idx < src_mesh["triangles"].Size(); ++idx) {
            dst_mesh.indices.push_back(src_mesh["triangles"][idx].GetUint());
        }

        dst_mesh.compute_vertex_normals();

        world_.objects.push_back({ dst_mesh, materials_.at(mat_idx) });
    }
}

} // crt
