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

extern const AssetHandleVt g_handle_base_vt;      // 0x4d39e0
extern const AssetHandleVt g_handle_ctxr_vt;      // 0x4d7d08
extern const AssetHandleVt g_handle_cfon_vt;      // 0x4d7ce0
extern const AssetHandleVt g_handle_cfx_vt;       // 0x4d7d18
extern const AssetHandleVt g_handle_font_vt;      // 0x4d7cd0

void entry_construct(AssetEntry* e, AssetObject* object);   // 0x1099fc
void entry_destruct(AssetEntry* e);                         // 0x106b00
void entry_reload(AssetEntry* e);                           // 0x106b58
void entry_lock(AssetEntry* e);                             // 0x1065f0
void entry_unlock(AssetEntry* e);                           // 0x106ed0
void entry_construct_named(AssetEntry* e, AssetObject* object, void* owner, const game::StdString* name);   // 0x107f30
AssetObject* entry_get(AssetEntry* e);                      // 0x1066c8
s32 entry_release(AssetEntry* e);                           // 0x1070d0

void handle_init(AssetHandle* h, const AssetHandleVt* vt, AssetEntry* e);
void handle_copy(AssetHandle* h, const AssetHandleVt* vt, const AssetHandle& from);
void handle_destruct(AssetHandle* h);
void handle_derived_destruct(void* h);
void handle_derived_delete(void* h);

}
