#pragma once
#include "gow1/render/dinkum_tree.h"
#include "sdk/libc/ps3std/tree.h"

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

void technique_map_erase(TechniqueTree* t, TechniqueTree::Node* n);
TechniqueTree::Node* technique_map_copy(TechniqueTree* t, TechniqueTree::Node* root,
                                        TechniqueTree::Node* where);
void technique_map_destruct(TechniqueTree* t);
TechniqueTree::Node* technique_map_insert_at(TechniqueTree* t, bool addleft, TechniqueTree::Node* where,
                                             const ps3std::MapPair<be<u32>, bep<CompiledTechnique>>* v);
TechniqueTree::Node* technique_map_insert(TechniqueTree* t,
                                          const ps3std::MapPair<be<u32>, bep<CompiledTechnique>>* v);

ShaderMap::Node* shader_map_insert_at(ShaderMap* t, bool addleft, ShaderMap::Node* where,
                                      const ShaderEntry* v);
void shader_map_erase(ShaderMap* t, ShaderMap::Node* n);
void shader_map_destruct(ShaderMap* t);
ShaderMap::Node* shader_map_insert(ShaderMap* t, const ShaderEntry* v);

}
