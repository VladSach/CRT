#ifndef CRT_FILESYSTEM_H
#define CRT_FILESYSTEM_H

#include "utility/types.h"
#include "utility/assert.h"

namespace crt {

inline void write(const char *filename, const char *data, u32 size)
{
    std::FILE *f = nullptr;
    fopen_s(&f, filename, "wb");
    ALWAYS_ASSERT(f, "Couldn't create/open:", filename);

    fwrite(data, sizeof(char), size, f);

    std::fclose(f);
}

} // crt

#endif // CRT_FILESYSTEM_H
