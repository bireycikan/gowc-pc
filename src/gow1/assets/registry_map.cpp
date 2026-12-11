#include "gow1/engine/lazy_registry.h"

namespace gowc::assets {

using engine::RegistryMap;

// @gow1 00402de0 @gow2 003e1e90
void registry_map_erase_subtree(RegistryMap* m, RegistryMap::Node* n) { m->erase_subtree(n); }

// @gow1 004030b8 @gow2 003e2168
RegistryMap::Node* registry_map_insert_at(RegistryMap* m, bool addleft, RegistryMap::Node* where,
                                          const ps3std::MapPair<be<u32>, engine::RegistryEntry>& v) {
    return m->insert_at(addleft, where, v);
}

// @gow1 00403938 @gow2 003e29e8
RegistryMap::Node* registry_map_erase(RegistryMap* m, RegistryMap::Node* where) { return m->erase(where); }

}
