#ifndef CRT_FILESYSTEM_H
#define CRT_FILESYSTEM_H

#include "utility/types.h"
#include "utility/assert.h"

#include <vector>

namespace crt {

inline void write_file(const char *filename, const char *data, u32 size)
{
    std::FILE *f = nullptr;
    fopen_s(&f, filename, "wb");
    ALWAYS_ASSERT(f, "Couldn't create/open:", filename);

    fwrite(data, sizeof(char), size, f);

    std::fclose(f);
}

inline b8 read_file(const char *path, std::vector<char> &out)
{
    std::FILE *f = nullptr;
    fopen_s(&f, path, "rb");
    // ALWAYS_ASSERT(f, "Couldn't create/open:", filename);
    if (!f) { return false; }

    fseek(f, 0, SEEK_END);
    const u32 size = static_cast<u32>(ftell(f));
    fseek(f, 0, SEEK_SET);

    out.resize(size);
    fread(out.data(), 1, size, f);

    fclose(f);

    return true;
}

} // crt

#endif // CRT_FILESYSTEM_H
