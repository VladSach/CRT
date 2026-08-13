#ifndef CRT_SERIALIZE_H
#define CRT_SERIALIZE_H

#include "renderer/Image.h"
#include "core/filesystem.h"
#include "utility/to_string.h"

namespace crt {

void serialize(const Image &img, const char * const filename);

} // crt

#endif // CRT_SERIALIZE_H
