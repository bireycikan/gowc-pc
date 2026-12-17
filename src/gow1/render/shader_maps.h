#pragma once
#include "gow1/render/dinkum_tree.h"
#include "sdk/ps3std/tree.h"

namespace gowc::render {

struct CompiledTechnique;

using TechniqueTree = ps3std::Map<be<u32>, bep<CompiledTechnique>>;
struct TechniqueMap : TechniqueTree {
    TechniqueMap() { construct(); }
    TechniqueMap(const TechniqueMap& o);
    TechniqueMap& operator=(const TechniqueMap&) = delete;
    ~TechniqueMap();                        // 0x3c2ca0
};
static_assert(sizeof(TechniqueMap) == 0xc);
using ShaderMap = ps3std::Map<be<u32>, TechniqueMap>;
static_assert(sizeof(ShaderMap::Node) == 0x20);
using ShaderEntry = ps3std::MapPair<be<u32>, TechniqueMap>;

void technique_map_erase(TechniqueTree* t, TechniqueTree::Node* n);                         // 0x3c1888
TechniqueTree::Node* technique_map_copy(TechniqueTree* t, TechniqueTree::Node* root,
                                        TechniqueTree::Node* where);                        // 0x3c1b60
void technique_map_destruct(TechniqueTree* t);                                              // 0x3c2ca0
TechniqueTree::Node* technique_map_insert_at(TechniqueTree* t, bool addleft, TechniqueTree::Node* where,
                                             const ps3std::MapPair<be<u32>, bep<CompiledTechnique>>* v);   // 0x3c3710
TechniqueTree::Node* technique_map_insert(TechniqueTree* t,
                                          const ps3std::MapPair<be<u32>, bep<CompiledTechnique>>* v);

ShaderMap::Node* shader_map_insert_at(ShaderMap* t, bool addleft, ShaderMap::Node* where,
                                      const ShaderEntry* v);                                // 0x3c2070
void shader_map_erase(ShaderMap* t, ShaderMap::Node* n);                                    // 0x3c2fc8
void shader_map_destruct(ShaderMap* t);                                                     // 0x3c3690
ShaderMap::Node* shader_map_insert(ShaderMap* t, const ShaderEntry* v);

}
