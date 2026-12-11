#pragma once
#include "gow1/game/std_string.h"

namespace gowc::assets {

struct AssetObject;
struct AssetObjectVt {
    void (*dtor)(AssetObject* self);
    void (*destroy)(AssetObject* self);   // 0x04
};
struct AssetObject {
    bep<const AssetObjectVt> vt;
};

struct AssetEntry {
    bep<AssetObject> object;   // 0x00
    be<s32> refs;              // 0x04
    be<s32> locks;             // 0x08
    be<u32> flags;             // 0x0c
    bep<void> owner;           // 0x10
    game::StdString name;      // 0x14
};
GOWC_SIZE(AssetEntry, 0x30);

struct AssetHandleVt {
    void (*dtor)(void* self);
    void (*destroy)(void* self);
};
struct AssetHandle {
    bep<const AssetHandleVt> vt;   // 0x00
    bep<AssetEntry> entry;         // 0x04
    u8 locked, _09[3];             // 0x08
};
static_assert(sizeof(AssetHandle) == 12);

extern const AssetHandleVt g_handle_base_vt;
extern const AssetHandleVt g_handle_ctxr_vt;
extern const AssetHandleVt g_handle_cfon_vt;
extern const AssetHandleVt g_handle_cfx_vt;
extern const AssetHandleVt g_handle_font_vt;

void entry_construct(AssetEntry* e, AssetObject* object);
void entry_destruct(AssetEntry* e);
void entry_reload(AssetEntry* e);
void entry_lock(AssetEntry* e);
void entry_unlock(AssetEntry* e);
void entry_construct_named(AssetEntry* e, AssetObject* object, void* owner, const game::StdString* name);
AssetObject* entry_get(AssetEntry* e);
s32 entry_release(AssetEntry* e);

void handle_init(AssetHandle* h, const AssetHandleVt* vt, AssetEntry* e);
void handle_copy(AssetHandle* h, const AssetHandleVt* vt, const AssetHandle& from);
void handle_destruct(AssetHandle* h);
void handle_derived_destruct(void* h);
void handle_derived_delete(void* h);

}
