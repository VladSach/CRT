#ifndef CRT_TEXTURE_H
#define CRT_TEXTURE_H

#include "math/vec2f.h"
#include "math/vec3f.h"
#include "resource/Image.h"

namespace crt {

struct AlbedoTexture {
    vec3f color = {};
};

struct EdgesTexture {
    vec3f edge_color = {};
    vec3f inner_color = {};
    f32 edge_width = 1.f;
};

struct CheckerTexture {
    vec3f color_a = {};
    vec3f color_b = {};
    f32 square_size = 1.f;
};

struct BitmapTexture {
    const Image *image = nullptr;
};

struct Texture {
    enum class Type {
        ALBEDO = 0,
        EDGES,
        CHECKER,
        BITMAP,

        MAX_TEXTURE_TYPE
    } type = Type::MAX_TEXTURE_TYPE;

    const char *name = "Noname";

    union {
        AlbedoTexture albedo;
        EdgesTexture edges;
        CheckerTexture checker;
        BitmapTexture bitmap;
    };

    vec3f sample(vec2f uv) const
    {
        switch (type) {
        case Type::ALBEDO: { return albedo.color; }
        case Type::EDGES: {
            const f32 width = edges.edge_width;
            if (uv.u < width || uv.v < width || (1 - uv.u - uv.v) < width) {
                return edges.edge_color;
            }
            return edges.inner_color;
        }
        case Type::CHECKER: {
            // vec2f st = uv * checker.square_size;
            // st = st - floor(st);
            vec2f st = floor(uv / checker.square_size);
            u32 cell_u = static_cast<u32>(st.u);
            u32 cell_v = static_cast<u32>(st.v);

            u32 parity = ((cell_u + cell_v) % 2 + 2) % 2;
            return parity ? checker.color_b : checker.color_a;
        }
        case Type::BITMAP: {
            u32 c_idx = static_cast<u32>(uv.u * bitmap.image->width());
            u32 r_idx = static_cast<u32>((1.f - uv.v) * bitmap.image->height());
            return bitmap.image->get_pixel(c_idx, r_idx);
        }

        default: { return .0f; }
        }
    }
};

} // crt

#endif // CRT_TEXTURE_H
