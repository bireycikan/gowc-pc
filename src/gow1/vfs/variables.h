#pragma once
#include "gow1/vfs/vfs.h"

namespace gowc::vfs {

struct Var;
struct Stream;
struct VarVt {
    void (*dtor)();                                     // 0x00
    void (*destroy)();                                  // 0x04
    void (*set_name)(Object* self, const char* name);   // 0x08
    void (*set_hash)(Object* self, u32 hash);           // 0x0c
    void (*slot_10)();
    double (*number)(Var* self);                        // 0x14
    void (*get_int)();      // 0x18
    void (*slot_1c)();
    void (*set_number)();   // 0x20
    void (*set_int)();      // 0x24
    void (*slot_28)();
    void (*slot_2c)();
    void (*set_value)();    // 0x30
    void (*load)();         // 0x34
};

struct Var : Object {
    be<u32> _10;        // 0x10
    be<u32> kind;       // 0x14
    bep<void> value;    // 0x18
};
static_assert(sizeof(Var) == 0x1c);

struct StringVar : Var {
    be<u32> size_flag;   // 0x1c
};
static_assert(sizeof(StringVar) == 0x20);

struct BitsVar : Var {
    be<u32> mask;   // 0x1c
};
static_assert(sizeof(BitsVar) == 0x20);

using VarHandler = void(Var* v);

extern const VarVt g_f32_vt;
extern const VarVt g_s32_vt;
extern const VarVt g_u32_vt;
extern const VarVt g_s16_vt;
extern const VarVt g_u16_vt;
extern const VarVt g_s8_vt;
extern const VarVt g_u8_vt;
extern const VarVt g_flag_vt;
extern const VarVt g_string_vt;
extern const VarVt g_f16_vt;
extern const VarVt g_bits_vt;
extern const VarVt g_bits16_vt;
extern const VarVt g_unorm16_vt;
extern const VarVt g_choice8_vt;
extern const VarVt g_choice_vt;

Var* add_f32(const char* dir, const char* name, void* value);
Var* add_s32(const char* dir, const char* name, void* value);
Var* add_u32(const char* dir, const char* name, void* value);
Var* add_s16(const char* dir, const char* name, void* value);
Var* add_u16(const char* dir, const char* name, void* value);
Var* add_s8(const char* dir, const char* name, void* value);
Var* add_u8(const char* dir, const char* name, void* value);
Var* add_flag(const char* dir, const char* name, void* value);
Var* add_f16(const char* dir, const char* name, void* value);

void add_object(const char* dir, Object* o);
void string_var_construct(StringVar* v, const char* name, char* buf, u32 size, u32 flag);
StringVar* add_string(const char* dir, const char* name, char* buf, u32 size);
StringVar* add_string_flagged(const char* dir, const char* name, char* buf, u32 size);
Var* add_f32_hashed(const char* dir, u32 hash, void* value);
Var* add_choice(const char* dir, const char* name, void* value, const void* names, u32 flags);
void end_group(const char* dir);
void set_handler(Var* v, VarHandler* fn);
s32 bits_get(const void* word, u32 shift, u32 width, u32 bias);
void bits_set(const void* from, void* word, u32 shift, u32 bias, u32 width);

}
