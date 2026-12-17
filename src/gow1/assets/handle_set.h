#pragma once
#include "gow1/assets/asset_handle.h"
#include "sdk/ps3std/vector.h"

namespace gowc::assets {

struct PackageLoader;

struct HandleSet;
struct HandleSetVt {
    void (*dtor)(HandleSet* self);
    void (*destroy)(HandleSet* self);   // 0x04
};

struct HandleSet {
    bep<const HandleSetVt> vt;                 // 0x00
    AssetHandle main;                          // 0x04
    ps3std::vector<AssetHandle> list;          // 0x10
    u8 locked;                                 // 0x20
    u8 ready;                                  // 0x21
    u8 collected;                              // 0x22
    u8 _23;
};
GOWC_OFFSET(HandleSet, list, 0x10);
GOWC_OFFSET(HandleSet, locked, 0x20);
GOWC_SIZE(HandleSet, 0x24);

extern const HandleSetVt g_handle_set_vt;   // 0x4d39d0

void handle_set_construct(HandleSet* s, const AssetHandle* h);   // 0x1081c8
void handle_set_destruct(HandleSet* s);                          // 0x107c10
void handle_set_delete(HandleSet* s);                            // 0x1078e0
void handle_set_collect(HandleSet* s, const game::StdString* name);        // 0x1084a0
void handle_set_collect_once(HandleSet* s, const game::StdString* name);   // 0x108c4c
void handle_set_lock(HandleSet* s);      // 0x108c6c
void handle_set_unlock(HandleSet* s);    // 0x107020
u8 handle_set_locked(const HandleSet* s);   // 0x1067a8
u8 handle_set_ready(HandleSet* s);          // 0x1067b0
u8 handle_set_loading(HandleSet* s);        // 0x106c4c

HandleSet* package_loader_open_set(HandleSet* out, PackageLoader* self, game::StdString* name);   // 0x2c51b0

void handle_vec_insert_n(ps3std::vector<AssetHandle>* v, AssetHandle* where, u32 count, const AssetHandle* val);   // 0x371820

void entry_construct_owned(AssetEntry* e, AssetObject* object, void* owner, const game::StdString* name);   // 0x106d48
void entry_construct_copy(AssetEntry* e, AssetObject* object, void* owner, const game::StdString* name);    // 0x106db4
void entry_unload(AssetEntry* e);   // 0x106a3c

}
