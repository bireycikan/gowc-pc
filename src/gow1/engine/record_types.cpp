#include "gow1/engine/flash_player.h"
#include <cstring>

#include "gow1/engine/record_types.h"
#include "engine/engine/sound_bank_load.h"

#include "gow1/engine/frame_registry.h"
#include "gow1/engine/level_file.h"
#include "gow1/engine/object.h"
#include "gow1/mem/heap.h"
#include "gow1/vfs/tweak_template.h"

extern "C" {
extern gowc::be<gowc::u32> g_006d03e4;
extern gowc::be<gowc::u32> g_006d03e8;
extern gowc::bep<void> g_006d03f0[16];
}
namespace gowc::flash {
u32 inst_remove_sprite(engine::FlashInst* f, engine::FlashSprite* s);   // 0x17b90c
engine::FlashSprite* inst_add_sprite(engine::FlashInst* f, const char* name);   // 0x18116c
engine::FlashInst* record_start(u8* rec);   // 0x181e44
}

namespace gowc::engine {

void class_record_load(void* record, void* payload);
void level_start_record(void* record, void* payload);
void level_done_record(void* record, void* payload);
void level_value_record(void* record, void* payload);
void level_vfs_record(void* record, void* payload);

namespace {

// @gow1 001c48b8
void instance_blob_record(void* record, void* payload) {
    auto* r = static_cast<RecordHeader*>(record);
    if (u16(r->flags) & kRecordOwnBuffer) r->flags = u16(u16(r->flags) | kRecordHeld);
    auto* p = static_cast<u8*>(payload);
    const char* path = reinterpret_cast<char*>(p + 4);
    const u32 n = u32(std::strlen(path));
    vfs::template_path_apply(path, p + 5 + n, s32(u32(r->size) - (n + 5)));
}

}

RecordTypes g_types;   // @gow1 006d0a40 @gow2-twin 008227f4

be<u32>& record_loader_stop() { return g_types.stop; }

// @gow1 001cd578
void record_type_add(u32 type, RecordLoader* loader) {
    g_types.count = s32(g_types.count) + 1;
    int i = 0;
    for (; i < 20; ++i) {
        if (type < u32(g_types.types[i].type)) {
            for (int j = 19; j > i; --j) g_types.types[j] = g_types.types[j - 1];
            break;
        }
    }
    g_types.types[i].loader = loader;
    g_types.types[i].type = type;
}

// @gow1 001cd61c
RecordLoader* record_type_find(u32 type) {
    u32 lo = 0, hi = 19;
    for (;;) {
        const u32 mid = (lo + hi) >> 1;
        const u32 t = g_types.types[mid].type;
        if (t == type) return g_types.types[mid].loader.get();
        if (type < t) {
            if (hi == mid) return nullptr;
            hi = mid;
        } else {
            if (lo == mid) return nullptr;
            lo = mid;
        }
    }
}

// @gow1 001cde34
void record_types_init() {
    mem::heap_push(mem::g_root_heap.get());
    auto* b = static_cast<RingBuffer*>(mem::alloc(0x14));
    ring_construct(b, 0x40000);
    g_types.scratch = b;
    mem::heap_pop();
    for (RecordType& t : g_types.types) t.type = 0x7fffffff;
    record_type_add(0x18, level_value_record);
    record_type_add(0x1e, class_record_load);
    record_type_add(0x28, level_begin_record);
    record_type_add(0x32, level_end_record);
    record_type_add(0x3c, empty_record);
    record_type_add(0x46, named_object_record);
    record_type_add(0x50, manager_slot_44_record);
    record_type_add(0x29a, named_object_record);
    record_type_add(0x309, manager_slot_44_record);
    record_type_add(0x6e, named_string_record);
    record_type_add(0x6f, named_blob_record);
    record_type_add(0x70, named_heap_record);
    record_type_add(0x71, level_vfs_record);
    record_type_add(0x72, instance_blob_record);
    record_type_add(0x378, level_start_record);
    record_type_add(999, level_done_record);
    record_type_add(200, reinterpret_cast<void (*)(void*, void*)>(flash::record_start));
    g_types.heap = mem::g_root_heap.get();
    g_types.ready = 1;
}

}
