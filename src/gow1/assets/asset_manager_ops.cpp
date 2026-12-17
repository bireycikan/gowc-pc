#include "gow1/fx/fx_tail.h"
#include "gow1/sound/scoped_timer.h"
#include "gow1/assets/asset_path.h"
#include "gow1/core/log.h"
#include "gow1/assets/asset_manager.h"
#include "gow1/assets/debug_report.h"
#include "gow1/assets/async_load.h"
#include "gow1/assets/embedded_asset.h"

#include <cstdint>
#include <cstring>

#include "gow1/engine/stopwatch.h"
#include "gow1/mem/heap.h"
#include "gow1/render/shared_count.h"
#include "sdk/cxxrt.h"
#include "sdk/libc.h"
#include "sdk/ps3std/exception.h"

extern "C" {
extern gowc::engine::Stopwatch g_00810348;
}

namespace gowc::xml { struct StdString; }
namespace gowc::xpath {
struct NamedStringObj; struct SharedBlockWords; struct XPathStreamFlags;
NamedStringObj* named_string_create(const xml::StdString* src, u32 field_34, const SharedBlockWords* block,
                                    u32 field_30);   // 0x314038
void stream_rotate_flags_left(XPathStreamFlags* self);   // 0x314008
void stream_set_flag_30(XPathStreamFlags* self);         // 0x313ff8
}

namespace gowc::assets {

namespace {

struct PendingNode {
    bep<PendingNode> next;
    bep<PendingNode> prev;
    bep<AsyncLoad> load;
    bep<void> extra;
};

bool name_eq_ci(const game::StdString* a, const game::StdString* b) {
    u32 la = a->size, lb = b->size;
    u32 n = la < lb ? la : lb;
    if (n && sdk::strnicmp(a->myptr(), b->myptr(), n) != 0) return false;
    return la == lb;
}

}

// @gow1 002c0e18 @gow2 001e3ff0
u8 asset_manager_always_true(AssetManager*) { return 1; }

// @gow1 002c13e4 @gow2 001e45bc
s32 asset_timed_decompress(u8* dest, be<u32>* dest_len, const u8* source, u32 source_len,
                           const game::StdString* name) {
    f64 t0 = sound::stopwatch_seconds(&g_00810348);
    if (s32(fx::g_asset_log.level) == 2) {
        debug_log("%s - 6_StartDecompression: %0.3f : %d\n", name->myptr(), t0, s32(source_len));
    }
    s32 r = gzip_uncompress(dest, dest_len, source, source_len);
    if (s32(fx::g_asset_log.level) == 2) {
        f64 t1 = sound::stopwatch_seconds(&g_00810348);
        debug_log("%s - 7_EndDecompression: %0.3f : %0.3fms : %d\n", name->myptr(), t1,
                    (t1 - t0) * 1000.0, s32(u32(*dest_len)));
    }
    return r;
}

struct AssetBuildRequest {
    bep<const game::StdString> name;   // 0x00
    bep<void> data;                    // 0x04
    be<s32> size;                      // 0x08
    bep<void> owner;                   // 0x0c
    be<u32> field_30;                  // 0x10
};
using AssetBuildFn = void(const AssetBuildRequest* req, void* out);

// @gow1 002c11fc @gow2 001e43d4
void asset_timed_build(AssetFactory* factory, const game::StdString* name, void* data, s32 size, u32 field_30,
                       void* out) {
    f64 t0 = sound::stopwatch_seconds(&g_00810348);
    if (s32(fx::g_asset_log.level) == 2) {
        debug_log("%s - 8_StartBuild: %0.3f : %d\n", name->myptr(), t0, size);
    }
    AssetBuildRequest req;
    req.data = data;
    req.size = size;
    req.field_30 = field_30;
    req.name = name;
    req.owner = factory->owner.px.get();
    reinterpret_cast<AssetBuildFn*>(factory->fn.get())(&req, out);
    if (s32(fx::g_asset_log.level) != 2) return;
    f64 t1 = sound::stopwatch_seconds(&g_00810348);
    debug_log("%s - 9_EndBuild: %0.3f : %0.3fms\n", name->myptr(), t1, (t1 - t0) * 1000.0f);
}

// @gow1 002c15f4 @gow2 001e47cc
void asset_shared_assign(AssetFactory* out, u32 w0, u32 fn, const render::SharedPtr<void>* src) {
    render::SharedCount* pn = src->pn.get();
    out->_00 = w0;
    out->owner.px = src->px.get();
    *reinterpret_cast<be<u32>*>(&out->fn) = fn;
    out->owner.pn = pn;
    if (pn) render::shared_add_ref(pn);
}

// @gow1 002c186c @gow2 001e4a44
void asset_factory_make_alt(AssetFactory* out, u32 zero, void (*fn)()) {
    out->owner.pn = nullptr;
    out->owner.px = nullptr;
    out->fn = fn;
    out->_00 = zero;
    out->owner.pn = render::shared_count_new(nullptr, &render::g_shared_count_ptr_vt);
}

// @gow1 002c0ee8 @gow2 001e40c0
void asset_manager_pump_pending(AssetManager* m) {
    auto* head = static_cast<PendingNode*>(m->pending.head.get());
    if (!head) return;
    s32 count = 0;
    s32 bytes = 0;
    for (PendingNode* n = head->next.get(); n != head; n = n->next.get()) {
        AsyncLoad* load = n->load.get();
        if (!load || async_flag_31(load) || async_flag_30(load) || !async_flag_28(load)) continue;
        ++count;
        if (count > 0xf) return;
        s32 hint = (load->vt.get() && load->vt.get()->size_hint) ? load->vt.get()->size_hint(load) : 0;
        bytes += hint;
        if (bytes > 0x1fffff) return;
    }
    for (PendingNode* n = head->next.get(); n != head; n = n->next.get()) {
        AsyncLoad* load = n->load.get();
        if (!load || async_flag_31(load) || async_flag_30(load) || async_flag_28(load)) continue;
        ++count;
        if (load->vt.get() && load->vt.get()->start) load->vt.get()->start(load);
        s32 hint = (load->vt.get() && load->vt.get()->size_hint) ? load->vt.get()->size_hint(load) : 0;
        bytes += hint;
        if (s32(fx::g_asset_log.level) != 0) {
            f64 t = sound::stopwatch_seconds(&g_00810348);
            debug_log("%s - 4_StartAsyncLoad: %0.3f : %d : %d\n", load->name.myptr(), t, count, bytes);
        }
        if (count > 0xf || bytes > 0x1fffff) return;
    }
}

// @gow1 002c1634 @gow2 001e480c
void asset_manager_cancel_pending_named(AssetManager* m, const game::StdString* name) {
    auto* head = static_cast<PendingNode*>(m->pending.head.get());
    if (!head) return;
    for (PendingNode* n = head->next.get(); n != head; n = n->next.get()) {
        AsyncLoad* load = n->load.get();
        if (load && name_eq_ci(&load->name, name)) async_set_flag_30(load);
    }
}

// @gow1 002c1128 @gow2 001e4300
void asset_manager_construct_c1(AssetManager* m) { asset_manager_construct(m); }

static void pending_unlink(AssetManager* m, PendingNode* node) {
    auto* head = static_cast<PendingNode*>(m->pending.head.get());
    if (!head || node == head) return;
    PendingNode* next = node->next.get();
    PendingNode* prev = node->prev.get();
    if (prev) prev->next = next;
    if (next) next->prev = prev;
    if (node->extra) {
        auto* pn = reinterpret_cast<render::SharedCount*>(node->extra.get());
        render::shared_release(pn);
    }
    mem::free_checked(node);
    m->pending.size = u32(m->pending.size) - 1;
}

static void pending_push(AssetManager* m, AsyncLoad* load, render::SharedCount* pn) {
    auto* head = static_cast<PendingNode*>(m->pending.head.get());
    auto* node = static_cast<PendingNode*>(mem::alloc_aligned(0x10, 4));
    PendingNode* tail = head->prev.get();
    node->next = head;
    node->prev = tail;
    node->load = load;
    node->extra = pn;
    if (pn) render::shared_add_ref(pn);
    tail->next = node;
    head->prev = node;
    m->pending.size = u32(m->pending.size) + 1;
}

static u32 fourcc_from_name(const game::StdString* name) {
    const char* p = name->myptr();
    u32 n = name->size;
    if (n < 4) return 0;
    const u8* b = reinterpret_cast<const u8*>(p + n - 4);
    return (u32(b[0]) << 24) | (u32(b[1]) << 16) | (u32(b[2]) << 8) | u32(b[3]);
}

static FactoryEntry* find_factory(AssetManager* m, u32 type) {
    auto* node = m->factories.find(type);
    if (node == m->factories.head.get()) return nullptr;
    return &node->value;
}

// @gow1 002c34b0 @gow2 001e6688
void asset_manager_remove_factory(AssetManager* m, u32 type) {
    auto* node = m->factories.lower_bound(type);
    if (node == m->factories.head.get() || type < u32(node->value.type)) return;
    FactoryMap::Node* next;
    factory_map_erase(&next, &m->factories, node);
}

// @gow1 002c3b2c @gow2 001e6d04
void asset_manager_add_to_build_list(AssetManager* m, AssetEntry* entry) {
    if (s32(fx::g_asset_log.level) != 0) {
        f64 t = sound::stopwatch_seconds(&g_00810348);
        debug_log("%s - 3_AddToBuildList: %0.3f\n", entry->name.myptr(), t);
    }
    u32 type = fourcc_from_name(&entry->name);
    FactoryEntry* fac = find_factory(m, type);
    if (!fac) {
        debug_log("No factory for asset %s\n", entry->name.myptr());
        if (!report_ignored()) {
            report_fatal(entry->name.myptr(), "No factory for asset!");
            debug_break();
        }
        return;
    }
    auto* load = reinterpret_cast<AsyncLoad*>(
        xpath::named_string_create(reinterpret_cast<const xml::StdString*>(&entry->name), u32(uintptr_t(entry)),
                                   reinterpret_cast<const xpath::SharedBlockWords*>(&fac->factory),
                                   u32(uintptr_t(entry->owner.get()))));
    auto* pn = render::shared_count_new(load, &g_async_load_count_vt);
    pending_push(m, load, pn);
    render::shared_release(pn);
}

// @gow1 002c1f18 @gow2 001e50f0
void asset_manager_tick(AssetManager* m, f64 budget) {
    engine::Stopwatch sw;
    engine::stopwatch_construct(&sw);
    asset_manager_pump_pending(m);

    auto* head = static_cast<PendingNode*>(m->pending.head.get());
    if (!head) {
        asset_manager_pump_pending(m);
        return;
    }
    for (PendingNode* n = head->next.get(); n != head;) {
        AsyncLoad* load = n->load.get();
        PendingNode* next = n->next.get();
        if (!load) {
            n = next;
            continue;
        }
        if (async_flag_31(load) || async_flag_30(load)) {
            if (s32(fx::g_asset_log.level) != 0) {
                f64 t = sound::stopwatch_seconds(&g_00810348);
                debug_log(async_flag_31(load) ? "%s - 5_LoadCompleted: %0.3f\n"
                                                : "%s - 5_LoadCancelled: %0.3f\n",
                            load->name.myptr(), t);
            }
            pending_unlink(m, n);
            n = next;
            head = static_cast<PendingNode*>(m->pending.head.get());
            continue;
        }
        if (load->vt.get() && load->vt.get()->complete) load->vt.get()->complete(load);
        if (f64(engine::stopwatch_elapsed(&sw)) > budget) break;
        n = n->next.get();
    }
    asset_manager_pump_pending(m);
}

// @gow1 002c1964 @gow2 001e4b3c
void asset_manager_build_entry(AssetManager* m, AssetEntry* entry) {
    auto* head = static_cast<PendingNode*>(m->pending.head.get());
    AsyncLoad* load = nullptr;
    PendingNode* node = nullptr;
    if (head) {
        for (PendingNode* n = head->next.get(); n != head; n = n->next.get()) {
            AsyncLoad* cand = n->load.get();
            if (!cand || !name_eq_ci(&cand->name, &entry->name)) continue;
            if (async_flag_30(cand)) xpath::stream_rotate_flags_left(reinterpret_cast<xpath::XPathStreamFlags*>(cand));
            load = cand;
            node = n;
            break;
        }
    }
    if (!load) {
        asset_manager_add_to_build_list(m, entry);
        head = static_cast<PendingNode*>(m->pending.head.get());
        if (head) {
            for (PendingNode* n = head->next.get(); n != head; n = n->next.get()) {
                AsyncLoad* cand = n->load.get();
                if (cand && name_eq_ci(&cand->name, &entry->name)) {
                    load = cand;
                    node = n;
                    break;
                }
            }
        }
    }
    if (!load) return;

    core::game_log("Sync build: %s\n", entry->name.myptr());
    if (!async_flag_28(load) && load->vt.get() && load->vt.get()->start) load->vt.get()->start(load);
    while (!async_flag_31(load)) {
        if (load->vt.get() && load->vt.get()->complete) load->vt.get()->complete(load);
        else break;
    }
    auto** slot = reinterpret_cast<AssetObject**>(static_cast<uintptr_t>(u32(load->field_34)));
    if (slot) entry->object = *slot;

    if (node) pending_unlink(m, node);
}

// @gow1 00419a48 @gow2 003f60d0
void factory_map_erase_subtree(FactoryMap* m, FactoryMap::Node* n) {
    while (!n->isnil) {
        factory_map_erase_subtree(m, n->right.get());
        FactoryMap::Node* l = n->left.get();
        if (render::SharedCount* pn = n->value.factory.owner.pn.get()) render::shared_release(pn);
        ps3std::deallocate(n);
        n = l;
    }
}

// @gow1 0041a3a8 @gow2 003f6a30
void factory_map_erase(FactoryMap::Node** out, FactoryMap* m, FactoryMap::Node* where) {
    if (where->isnil) ps3std::throw_out_of_range("invalid map/set<T> iterator");
    render::SharedCount* pn = where->value.factory.owner.pn.get();
    *out = m->erase(where);
    if (pn) render::shared_release(pn);
}

namespace {
// @gow1 0041992c @gow2 003f5fb4
void load_count_dtor(render::SharedCount* self) { self->vt = &render::g_shared_count_base_vt; }
// @gow1 00419a14 @gow2 003f609c
void load_count_destroy_self(render::SharedCount* self) {
    self->vt = &render::g_shared_count_base_vt;
    mem::free_checked(self);
}
// @gow1 00419938 @gow2 003f5fc0
void load_count_dispose(render::SharedCount* self) {
    auto* load = static_cast<AsyncLoad*>(static_cast<render::SharedCountPtr*>(self)->px.get());
    if (load) load->vt->destroy(load);
}
void load_count_destroy(render::SharedCount* self) {
    if (self) self->vt->destroy_self(self);
}
// @gow1 004198e0 @gow2 003f5f68
void* load_count_get_deleter(render::SharedCount*) { return nullptr; }
}

const render::SharedCountVt g_async_load_count_vt = {   // @gow1 004d98d0 @gow2 005145e8
    load_count_dtor, load_count_destroy_self, load_count_dispose, load_count_destroy, load_count_get_deleter,
};

// @gow1 00419920 @gow2 003f5fa8
void asset_manager_base_destruct(AssetManager* m) { m->vt = &g_asset_manager_base_vt; }
// @gow1 004198f0 @gow2 003f5f78
void asset_manager_base_destroy(AssetManager* m) {
    m->vt = &g_asset_manager_base_vt;
    mem::free_checked(m);
}
const AssetManagerVt g_asset_manager_base_vt = {   // @gow1 004d98f0 @gow2 00514608
    asset_manager_base_destruct, asset_manager_base_destroy, sdk::pure_virtual_called, sdk::pure_virtual_called,
    sdk::pure_virtual_called, nullptr,
};

static void asset_manager_tear_down(AssetManager* m) {
    m->vt = &g_asset_manager_vt;
    auto* head = static_cast<PendingNode*>(m->pending.head.get());
    for (PendingNode* n = head->next.get(); n != head; n = n->next.get())
        xpath::stream_set_flag_30(reinterpret_cast<xpath::XPathStreamFlags*>(n->load.get()));

    m->pending.size = 0;
    head = static_cast<PendingNode*>(m->pending.head.get());
    PendingNode* n = head->next.get();
    head->next = head;
    head->prev = head;
    while (n != m->pending.head.get()) {
        PendingNode* next = n->next.get();
        if (auto* pn = static_cast<render::SharedCount*>(n->extra.get())) render::shared_release(pn);
        mem::free_checked(n);
        n = next;
    }
    mem::free_checked(n);
    m->pending.head = nullptr;

    factory_map_erase_subtree(&m->factories, m->factories.head->parent.get());
    auto* fh = m->factories.head.get();
    m->factories.size = 0;
    fh->parent = fh;
    fh->left = fh;
    fh->right = fh;
    mem::free_checked(m->factories.head.get());
    m->factories.size = 0;
    m->factories.head = nullptr;
    m->vt = &g_asset_manager_base_vt;
}

// @gow1 002c355c @gow2 001e6734 @gow1 002c37bc @gow2 001e6994
void asset_manager_destruct(AssetManager* m) { asset_manager_tear_down(m); }

// @gow1 002c312c @gow2 001e6304
void asset_manager_destroy(AssetManager* m) {
    asset_manager_tear_down(m);
    mem::free_checked(m);
}

}
