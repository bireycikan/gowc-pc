#include "gow1/assets/asset_manager.h"
#include "gow1/assets/loader_containers.h"

#include <cstdint>

#include "gow1/mem/heap.h"
#include "gow1/render/shared_count.h"

namespace gowc::assets {

// @gow1 002c4520 @gow2 003296f0
void package_loader_notify_existing(PackageLoader* l, const game::StdString* name) {
    auto* node = l->assets_by_name.find(*name);
    if (node == l->assets_by_name.head.get()) return;
    AssetDirectory* dir = l->directory.px.get();
    if (!dir || !dir->vt.get() || !dir->vt.get()->slot_0c) return;
    reinterpret_cast<void (*)(AssetDirectory*, AssetHandle*)>(dir->vt.get()->slot_0c)(
        dir, &node->value.handle);
}

// @gow1 002c4d98 @gow2 00329f68 @gow1 002c4f30 @gow2 0032a100
void package_loader_destruct(PackageLoader* l) {
    l->vt = &g_package_loader_vt;
    if (l->directory.pn) render::shared_release(l->directory.pn.get());
    deps_map_destruct(&l->assets);
    name_map_destruct(&l->assets_by_name);
}

}
