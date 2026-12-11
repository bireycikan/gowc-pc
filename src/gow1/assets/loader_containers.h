#pragma once
#include "gow1/assets/asset_manager.h"

namespace gowc::assets {

[[noreturn]] void deps_vec_xlen();
void deps_vec_tidy(ps3std::vector<ps3std::string>* v);
ps3std::string* deps_string_assign(ps3std::string* s, const ps3std::string* right, u32 roff, u32 count);
void deps_vec_insert_n(ps3std::vector<ps3std::string>* v, ps3std::string* where, u32 count,
                       const ps3std::string* val);
void deps_vec_push_back(ps3std::vector<ps3std::string>* v, const ps3std::string* val);

void deps_map_erase_subtree(PackageDepsMap* m, PackageDepsMap::Node* n);
void deps_map_insert_at(PackageDepsMap::Node** out, PackageDepsMap* m, bool addleft, PackageDepsMap::Node* where,
                        const PackageDeps* value);
PackageDepsMap::Node* deps_map_insert(PackageDepsMap* m, const PackageDeps* value);
void deps_map_destruct(PackageDepsMap* m);

void name_map_erase_subtree(AssetNameMap* m, AssetNameMap::Node* n);
void name_map_insert_at(AssetNameMap::Node** out, AssetNameMap* m, bool addleft, AssetNameMap::Node* where,
                        const AssetNameEntry* value);
AssetNameMap::Node* name_map_insert(AssetNameMap* m, const AssetNameEntry* value);
void name_map_destruct(AssetNameMap* m);

}
