#include "gow1/render/shader_path.h"

#include <string>

#include "gow1/core/crc32.h"

namespace gowc::render {

// @gow1 00203da0 @gow2 00175d98 @gow1 00204f10 @gow2 00176f08
void shader_path_construct(ShaderPath* p, const char* fx_name) {
    std::string path = std::string("$/enginesupport/shaders/PS3") + (fx_name + 0x17);
    const std::size_t dot = path.find(".fx");
    path = path.substr(0, dot) + ".ps3fx";
    game::construct(&p->path, path.c_str());
    p->crc = crc::crc32_name_upper(p->path.myptr());
}

}
