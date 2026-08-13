#include "Scene.h"

#include "filesystem.h"
#include "utility/to_string.h"

// To silence warnings
// https://github.com/Tencent/rapidjson/issues/1131
#define RAPIDJSON_NOMEMBERITERATORCLASS
#include "rapidjson/document.h"
#include "rapidjson/error/en.h"

namespace crt {

void Scene::parse_json(const char *path)
{
    std::vector<char> json;
    read_file(path, json);

    rapidjson::Document doc;
    rapidjson::ParseResult error = doc.Parse(json.data());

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

    // Get Settings
    const rapidjson::Value &bg = doc["settings"]["background_color"];
    ALWAYS_ASSERT(bg.IsArray() && bg.Size() == 3);

    settings_.bg_color = parse_vec3f(bg);
    settings_.size[0] = doc["settings"]["image_settings"]["width"].GetFloat();
    settings_.size[1] = doc["settings"]["image_settings"]["height"].GetFloat();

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

    // Get Materials
    const rapidjson::Value &materials = doc["materials"];
    ALWAYS_ASSERT(materials.IsArray());

    std::vector<Material> src_mats;
    src_mats.reserve(materials.Size());

    for (u32 i = 0; i < materials.Size(); ++i) {
        const rapidjson::Value &src_material = materials[i];

        Material dst_material = {};
        dst_material.type = parse_material(src_material["type"]);
        dst_material.is_smooth = src_material["smooth_shading"].GetBool();

        switch (dst_material.type) {
        case Material::Type::REFRACTIVE: {
            dst_material.ior = src_material["ior"].GetFloat();
        } break;
        default:
            dst_material.albedo = parse_vec3f(src_material["albedo"]);
        }

        src_mats.push_back(dst_material);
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
        }

        // Triangulated model
        ALWAYS_ASSERT(src_mesh["triangles"].Size() % 3 == 0);

        dst_mesh.indices.reserve(src_mesh["triangles"].Size());

        for (u32 idx = 0; idx < src_mesh["triangles"].Size(); ++idx) {
            dst_mesh.indices.push_back(src_mesh["triangles"][idx].GetUint());
        }

        dst_mesh.compute_vertex_normals();

        world_.objects.push_back({ dst_mesh, src_mats.at(mat_idx) });
    }
}

} // crt
