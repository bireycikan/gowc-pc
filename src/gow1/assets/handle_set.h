#pragma once
#include "gow1/assets/asset_handle.h"
#include "sdk/libc/ps3std/vector.h"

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

extern const HandleSetVt g_handle_set_vt;

void handle_set_construct(HandleSet* s, const AssetHandle* h);
void handle_set_destruct(HandleSet* s);
void handle_set_delete(HandleSet* s);
void handle_set_collect(HandleSet* s, const game::StdString* name);
void handle_set_collect_once(HandleSet* s, const game::StdString* name);
void handle_set_lock(HandleSet* s);
void handle_set_unlock(HandleSet* s);
u8 handle_set_locked(const HandleSet* s);
u8 handle_set_ready(HandleSet* s);
u8 handle_set_loading(HandleSet* s);

HandleSet* package_loader_open_set(HandleSet* out, PackageLoader* self, game::StdString* name);

void handle_vec_insert_n(ps3std::vector<AssetHandle>* v, AssetHandle* where, u32 count, const AssetHandle* val);

void entry_construct_owned(AssetEntry* e, AssetObject* object, void* owner, const game::StdString* name);
void entry_construct_copy(AssetEntry* e, AssetObject* object, void* owner, const game::StdString* name);
void entry_unload(AssetEntry* e);

}
