#include <cstring>

#include "gow1/vfs/vfs.h"

extern "C" {
extern char g_0052b768[12];
extern gowc::bep<gowc::mem::Pool> g_006d09a4;
}

namespace gowc::vfs {

namespace {
Cursor* cur() { return g_vfs.cursor.get(); }
void dir_remove_child(Dir* d, Object* child) { d->vt->remove(d, child); }
}

// @gow1 001c77cc
void cursor_first(Cursor* c) {
    Dir* d = c->dir.get();
    c->current = d->vt->count(d) > 0 ? d->vt->child(d, 0) : nullptr;
}

// @gow1 001c7874
void cursor_last(Cursor* c) {
    Dir* d = c->dir.get();
    if (d->vt->count(d) > 0) {
        Dir* e = c->dir.get();
        c->current = e->vt->child(e, e->vt->count(e) - 1);
    } else {
        c->current = nullptr;
    }
}

// @gow1 001c7c58
void cursor_next(Cursor* c, s32 wrap) {
    const s16 from = s16(dir_index_of(c->dir.get(), c->current.get()) + 1);
    Dir* d = c->dir.get();
    const s16 n = d->vt->count(d);
    if (n <= from) {
        if (wrap != 0) cursor_first(c);
        return;
    }
    for (s16 i = from; i < n; i++) {
        Dir* e = c->dir.get();
        Object* o = e->vt->child(e, i);
        if (s32(u32(o->flags)) < 0) {
            c->current = o;
            return;
        }
    }
}

// @gow1 001c81fc
void cursor_prev(Cursor* c, s32 wrap) {
    const s16 from = s16(dir_index_of(c->dir.get(), c->current.get()) - 1);
    if (from < 0) {
        if (wrap != 0) cursor_last(c);
        return;
    }
    for (s16 i = from; i >= 0; i--) {
        Dir* e = c->dir.get();
        Object* o = e->vt->child(e, i);
        if (s32(u32(o->flags)) < 0) {
            c->current = o;
            return;
        }
    }
}

// @gow1 001c52f8
void dir_remove_leaves(Dir* d) {
    for (s32 i = d->vt->count(d) - 1; i >= 0; i--) {
        Object* o = d->vt->child(d, i);
        const u32 t = o->type();
        if (t == kTypeDir || t == kTypeGroup || t == kTypeDir5)
            dir_remove_leaves(static_cast<Dir*>(o));
        else
            d->vt->remove(d, o);
    }
}

// @gow1 001c5c9c
Object* dir_find_hashed(Dir* d, u32 hash, s16 start, be<u16>* index) {
    if (index) *index = 0;
    if (name_hash("..", 0) == hash) return d->parent.get();
    const s32 count = d->vt->count(d);
    s32 from = start > 0 ? start : 0;
    if (count <= from) from = count;
    for (s32 i = from; i < count; ++i) {
        Object* o = d->vt->child(d, i);
        if (u32(o->hash) == hash) {
            if (index) *index = u16(i);
            return o;
        }
    }
    for (s32 i = 0; i < from; ++i) {
        Object* o = d->vt->child(d, i);
        if (u32(o->hash) == hash) {
            if (index) *index = u16(i);
            return o;
        }
    }
    return nullptr;
}

// @gow1 001c7da0
Object* cursor_find_var(Cursor* c, const char* path) {
    if (cursor_find_from(c, path, c->dir.get(), 0, nullptr) == nullptr) return nullptr;
    const char* name = cursor_walk(c, path, false);
    Object* o = dir_find(c->dir.get(), name, 0, nullptr);
    if (o != nullptr && (u32(o->flags) & 0x78000000u) == 0x20000000u) return o;
    return nullptr;
}

// @gow1 001c7e94
void cursor_remove_leaves(Cursor* c, const char* path) {
    cursor_walk(c, path, true);
    Dir* d = c->dir.get();
    dir_find(d, "..", 0, nullptr);
    dir_remove_leaves(d);
}

// @gow1 001c7ef4
void cursor_remove_dir(Cursor* c, const char* path) {
    const char* name = cursor_walk(c, path, true);
    auto* parent = static_cast<Dir*>(dir_find(c->dir.get(), "..", 0, nullptr));
    Object* o = dir_find(parent, name, 0, nullptr);
    dir_remove_child(parent, o);
    cursor_set_dir(c, c->root.get());
    cursor_first(c);
}

// @gow1 001c7fb0
void cursor_remove(Cursor* c, const char* path) {
    const char* name = cursor_walk(c, path, false);
    Object* o = dir_find(c->dir.get(), name, 0, nullptr);
    dir_remove_child(c->dir.get(), o);
}

// @gow1 001c8024
void cursor_add(Cursor* c, Object* o) { dir_add(c->dir.get(), o); }

// @gow1 001c447c
Object* find_var(const char* path) { return cursor_find_var(cur(), path); }
// @gow1 001c44b0
void remove_leaves(const char* path) { cursor_remove_leaves(cur(), path); }
// @gow1 001c44e0
void remove_dir(const char* path) { cursor_remove_dir(cur(), path); }
// @gow1 001c4510
void remove(const char* path) { cursor_remove(cur(), path); }
// @gow1 001c4540
Object* find_here(const char* path) {
    Cursor* c = cur();
    return cursor_find_from(c, path, c->dir.get(), 0, nullptr);
}

// @gow1 001c4580
Object* find_in(const char* path, const char* name) {
    char buf[0x88];
    std::strcpy(buf, path);
    const size_t n = std::strlen(buf);
    buf[n + 1] = 0;
    buf[n] = '/';
    std::strcat(buf, name);   // @lib gow1 00323894 strcat
    return find_here(buf);
}

// @gow1 001c4808
const char* game_art_root() {
    if (g_0052b768[0] != char(-1)) return g_0052b768;
    std::memcpy(g_0052b768, "VFS/GameArt", 12);
    return g_0052b768;
}

// @gow1 001c85f4
void tweak_links_pool_destroy() {
    mem::pool_destroy(g_006d09a4.get());
    g_006d09a4 = nullptr;
}

}
