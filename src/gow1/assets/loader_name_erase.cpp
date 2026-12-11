#include "gow1/assets/asset_manager.h"
#include "gow1/assets/loader_containers.h"

#include "gow1/render/dinkum_tree.h"

namespace gowc::assets {

// @gow1 0041cff0 @gow2 0046bf28
void name_map_erase_subtree(AssetNameMap* m, AssetNameMap::Node* n) { m->erase_subtree(n); }

}
