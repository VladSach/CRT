#ifndef CRT_FILESYSTEM_H
#define CRT_FILESYSTEM_H

#include "utility/types.h"

#include <vector>
#include <string>

namespace crt {

void write_file(const char *filename, const char *data, u32 size);

b8 read_file(const char *path, std::vector<char> &out);

std::string find_relative(const char *full_path, const char *relative_path);

} // crt

#endif // CRT_FILESYSTEM_H
