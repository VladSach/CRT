#include "filesystem.h"

#include "utility/assert.h"

namespace crt {

void write_file(const char *filename, const char *data, u32 size)
{
    std::FILE *f = nullptr;
    fopen_s(&f, filename, "wb");
    ALWAYS_ASSERT(f, "Couldn't create/open:", filename);

    fwrite(data, sizeof(char), size, f);

    std::fclose(f);
}

b8 read_file(const char *path, std::vector<char> &out)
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

std::string find_relative(const char *full_path, const char *relative_path)
{
    std::string dir = full_path;
    u64 slash_pos = dir.find_last_of('/');
    dir = (slash_pos == std::string::npos) ? "" : dir.substr(0, slash_pos);
    return dir + relative_path;
}

} // crt
