#include "gowc/game.h"
#include "gow1/mem/heap.h"
#include "gow1/engine/rb_tree.h"
#include "gow1/engine/name_hash.h"
#include "gow1/engine/frame_registry.h"
#if GOWC_GAME == 2
#include "gow2/engine/dyna_desc.h"
#endif

namespace gowc::engine {

namespace {

#if GOWC_GAME == 1
void* entry_alloc() { return mem::alloc(8); }
void entry_free(void* p) { mem::free_checked(p); }
#else
void* entry_alloc() { return string_node_alloc(); }   // 0x2aa9a8
void entry_free(void* p) { string_node_free(p); }     // 0x2aa8f0
#endif

}

namespace {

struct Frame {
    be<u32> _00;
    bep<RbNode> registry;
};

struct NameEntry {
    be<u32> hash;
    be<u32> value;
};

// @gow1 001b69ac @gow2 002aa704
void upper_copy(char* dst, const char* src) {
    for (int i = 0; i < 0x18; ++i) {
        char c = src[i];
        if (u8(c - 'a') < 26) c = char(c - 0x20);
        dst[i] = c;
        if (!c) return;
    }
}

#if GOWC_GAME == 1
// @gow1 001b6a68 @gow1 001b6a08
void name_entry_init(NameEntry* e, const char* name, u32 value) {
    char upper[40];
    upper_copy(upper, name);
    upper[0x18] = 0;
    const u32 h = name_hash_cased(upper, 0);
    e->value = value;
    e->hash = h;
}
#endif

}
void upper_copy_ext(char* dst, const char* src) { upper_copy(dst, src); }

// @gow1 001b6f1c @gow2 002aa7ac @gow2 002aadc0 @gow1 001b7014
static NameEntry* frame_entry(void* frame, const char* name) {
    char upper[40];
    upper_copy(upper, name);
    upper[0x18] = 0;
    auto* f = static_cast<Frame*>(frame);
    RbNode* n = rb_find(&f->registry, name_hash_cased(upper, 0));
    NameEntry* e = nullptr;
    u32 missing = 1;
    if (n) {
        e = ptr<NameEntry>(u32(n->value) & 0x7fffffff);
        missing = e ? 0 : 1;
    }
    f->_00 = missing;
    return e;
}

// @gow1 001b6fac @gow2 002aae50
u32 frame_find(void* frame, const char* name) {
    NameEntry* e = frame_entry(frame, name);
    return e ? u32(e->value) : 0;
}

// @gow1 001b6bf4 @gow2 002aacf8
static NameEntry* frame_entry_hash(void* frame, u32 hash) {
    auto* f = static_cast<Frame*>(frame);
    RbNode* n = rb_find(&f->registry, hash);
    NameEntry* e = nullptr;
    u32 missing = 1;
    if (n) {
        e = ptr<NameEntry>(u32(n->value) & 0x7fffffff);
        missing = e ? 0 : 1;
    }
    f->_00 = missing;
    return e;
}

// @gow1 001b6c54 @gow2 002aad58
u32 frame_find_hash(void* frame, u32 hash) {
    NameEntry* e = frame_entry_hash(frame, hash);
    return e ? u32(e->value) : 0;
}

// @gow1 001b6fe0 @gow2 002aae84
bool frame_has(void* frame, const char* name) { return frame_entry(frame, name) != nullptr; }

// @gow1 001b70a4 @gow2 002aa83c
void frame_set(void* frame, const char* name, u32 value) { frame_entry(frame, name)->value = value; }

// @gow1 001b70d8 @gow2 002aa870
u32 frame_get(void* frame, const char* name) { return frame_entry(frame, name)->value; }

// @gow1 001b6e40 @gow2 002aab48
void frame_remove(void* frame, const char* name) {
    char upper[40];
    upper_copy(upper, name);
    upper[0x18] = 0;
    auto* f = static_cast<Frame*>(frame);
    RbNode* n = rb_find(&f->registry, name_hash_cased(upper, 0));
    entry_free(ptr<void>(u32(n->value) & 0x7fffffff));
    rb_erase(&f->registry, n);
}

// @gow1 001b6cbc @gow2 002aa948
void frame_remove_hash(void* frame, u32 hash) {
    auto* f = static_cast<Frame*>(frame);
    RbNode* n = rb_find(&f->registry, hash);
    entry_free(ptr<void>(u32(n->value) & 0x7fffffff));
    rb_erase(&f->registry, n);
}

// @gow1 001b6ad4 @gow2 002aa760 @gow2 002aa76c
static void name_entry_init_hash(NameEntry* e, u32 hash, u32 value) {
    e->value = value;
    e->hash = hash;
}

// @gow1 001b6d20 @gow2 002aaa70
u32 frame_register_hash(void* frame, u32 hash, u32 value) {
    auto* e = static_cast<NameEntry*>(entry_alloc());
    name_entry_init_hash(e, hash, value);
    rb_node_create(&static_cast<Frame*>(frame)->registry, addr_of(e), e->hash);
    return e->hash;
}

// @gow1 001b6db0 @gow2 002aaafc
u32 frame_register(void* frame, const char* name, u32 value) {
#if GOWC_GAME == 1
    auto* e = static_cast<NameEntry*>(mem::alloc(8));
    name_entry_init(e, name, value);
    rb_node_create(&static_cast<Frame*>(frame)->registry, addr_of(e), e->hash);
    return e->hash;
#else
    return frame_register_hash(frame, name_hash(name, 0), value);
#endif
}

}

namespace gowc::game {

// @gow1 001bd904 @gow2 002500cc @gow2 002b2418
void frame_register_current(const char* name, void* value) {
    engine::frame_register(engine::current_frame(), name, addr_of(value));
}

}
