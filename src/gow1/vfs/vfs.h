#pragma once
#include "gowc/types.h"
#include "gow1/mem/heap.h"

namespace gowc::media { struct File; }

namespace gowc::vfs {

enum : u32 { kTypeVar = 4, kTypeDir = 3, kTypeDir5 = 5, kTypeGroup = 6 };

struct Object;
struct Dir;
struct ObjectVt {
    void (*dtor)(Object* self);                        // 0x00
    void (*destroy)(Object* self);                     // 0x04
    void (*set_name)(Object* self, const char* name);  // 0x08
    void (*set_hash)(Object* self, u32 hash);          // 0x0c
    void (*remove_at)(Dir* self, s32 i);               // 0x10
    s16 (*remove)(Dir* self, Object* child);           // 0x14
    void (*open)(Dir* self);                           // 0x18
    Object* (*child)(Dir* self, s32 i);                // 0x1c
    s16 (*count)(Dir* self);                           // 0x20
    void (*erase_at)(Dir* self, s32 i);                // 0x24
    void (*erase_at_quiet)(Dir* self, s32 i);          // 0x28
};

struct Object {
    bep<const ObjectVt> vt;   // 0x00
    be<u32> hash;             // 0x04
    bep<Dir> parent;          // 0x08
    be<u32> flags;            // 0x0c
    u32 type() const { return (u32(flags) >> 27) & 0xf; }
};
static_assert(sizeof(Object) == 0x10);

struct ListNode {
    bep<ListNode> next;
    bep<Object> value;
};

struct Dir : Object {
    bep<bep<ListNode>> owner;   // 0x10
    bep<bep<Object>> children;  // 0x14
    be<u32> dirty;              // 0x18
    be<s16> _1c;                // 0x1c
    be<s16> cursor;             // 0x1e
    be<u16> child_count;        // 0x20
    be<u16> capacity;           // 0x22
};
static_assert(sizeof(Dir) == 0x24);

struct Cursor {
    bep<Object> current;   // 0x00
    bep<Dir> dir;          // 0x04
    bep<Dir> root;         // 0x08
};
static_assert(sizeof(Cursor) == 0xc);

struct State {
    bep<mem::Pool> pools[12];   // 0x00
    bep<mem::Heap> heap;        // 0x30
    bep<Cursor> cursor;         // 0x34
    bep<ListNode> owner;        // 0x38
    bep<Dir> root;              // 0x3c
};
static_assert(sizeof(State) == 0x40);
extern State g_vfs;
extern be<u32> g_vfs_loading;

u32 name_hash(const char* s, u32 h);
u32 name_hash_nocase(const char* s, u32 h);

void object_set_name(Object* o, const char* name);
void object_set_hash(Object* o, u32 hash);
mem::Pool* pool_for(u32 size);
void list_push(bep<ListNode>* list, Object* o);
void object_construct(Object* o, const char* name, u32 type);
void dir_construct(Dir* d, Dir* parent, const char* name, u32 type);
void object_construct_hashed(Object* o, u32 hash, u32 type);
extern const ObjectVt g_object_vt;
extern const ObjectVt g_dir_vt;
void dir_open(Dir* d);
Object* dir_child(Dir* d, s32 i);
s16 dir_count(Dir* d);
void dir_add(Dir* d, Object* child);
void mark_dirty(Dir* d);
void list_remove(bep<ListNode>* list, Object* o);
void object_destruct(Object* o);
s16 dir_index_of(Dir* d, Object* child);
void dir_erase_at(Dir* d, s32 i);
void dir_remove_at(Dir* d, s32 i);
s16 dir_remove(Dir* d, Object* child);
void dir_clear(Dir* d);
void dir_erase_quiet(Dir* d, s32 i);
void dir_free_children(Dir* d);
void dir_destruct(Object* o);
void dir_destroy(Object* o);
Object* dir_find(Dir* d, const char* name, s16 start, be<u16>* index);
Dir* dir_create(Dir* parent, const char* name);
Dir* group_create(Dir* parent, const char* name);

void cursor_set_dir(Cursor* c, Dir* d);
void cursor_set_root(Cursor* c, Dir* d);
const char* cursor_walk(Cursor* c, const char* path, bool last);
const char* cursor_walk_all(Cursor* c, const char* path);
void cursor_enter(Cursor* c, const char* name);
Dir* cursor_make_dir(Cursor* c, const char* path);
Dir* cursor_make_group(Cursor* c, const char* path);

Object* cursor_find(Cursor* c, const char* path);
Object* find(const char* path);
Dir* make_dir(const char* path);
Dir* make_group(const char* path);
void change_dir(const char* path);

void init();
void frame_add_instance(ListNode* frame, void* tmpl, void* instance);
void frame_release(ListNode* frame);

const char* path_element(char* out, const char* path);
Object* cursor_find_from(Cursor* c, const char* path, Object* from, s16 start, be<u16>* index);

struct Stream;
struct StreamVt {
    void (*dtor)(Stream* self);                       // 0x00
    void (*destroy)(Stream* self);                    // 0x04
    void (*read)(Stream* self, void* out, u32 n);     // 0x08
    u8 (*peek)(Stream* self);                         // 0x0c
};
struct Stream {
    bep<const StreamVt> vt;   // 0x00
    be<u32> writing;          // 0x04
};
static_assert(sizeof(Stream) == 8);
extern const StreamVt g_stream_vt;
void stream_destruct(Stream* s);

struct FileStream : Stream {
    be<s32> size;              // 0x08
    be<s32> pos;               // 0x0c
    be<s32> count;             // 0x10
    bep<media::File> file;     // 0x14
    bep<u8> buf;               // 0x18
};
static_assert(sizeof(FileStream) == 0x1c);
extern const StreamVt g_file_stream_vt;
void file_stream_construct(FileStream* s, media::File* f);
void file_stream_destruct(FileStream* s);
bool file_stream_at_end(const FileStream* s);

struct ScratchStream : Stream {
    be<u16> pos;               // 0x08
    be<u16> size;              // 0x0a
    bep<u8> data;              // 0x0c
};
static_assert(sizeof(ScratchStream) == 0x10);
extern const StreamVt g_scratch_stream_vt;
void scratch_stream_destruct(ScratchStream* s);

s32 load(media::File* f, Cursor* c, const char* name, s32 limit);
s32 load_tweaks(const char* name, const char* dir, s32 limit);

}
