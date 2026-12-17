#pragma once
#include "gow1/assets/asset_handle.h"

namespace gowc::assets {

struct PackageLoader;

struct AssetFactoryParams {
    bep<game::StdString> name;     // 0x00
    bep<u8> data;                  // 0x04
    be<u32> size;                  // 0x08
    be<u32> _0c;                   // 0x0c
    bep<PackageLoader> loader;     // 0x10
};
using AssetFactoryFn = void (*)(const AssetFactoryParams* params, bep<AssetObject>* result);

s32 gzip_uncompress(u8* dest, be<u32>* dest_len, const u8* source, u32 source_len);   // 0x10683c

AssetObject* create_embedded_asset(const u8* gz, u32 gz_size, AssetFactoryFn factory, PackageLoader* loader,
                                   game::StdString* name);   // 0x2c6a88

}
