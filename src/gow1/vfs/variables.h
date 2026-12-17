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

extern const VarVt g_f32_vt;      // 0x4d6d30
extern const VarVt g_s32_vt;      // 0x4d6c70
extern const VarVt g_u32_vt;      // 0x4d6cb0
extern const VarVt g_s16_vt;      // 0x4d6c30
extern const VarVt g_u16_vt;      // 0x4d0ef0
extern const VarVt g_s8_vt;       // 0x4d6bb0
extern const VarVt g_u8_vt;       // 0x4d6bf0
extern const VarVt g_flag_vt;     // 0x4d6ab0
extern const VarVt g_string_vt;   // 0x4d69f0
extern const VarVt g_f16_vt;      // 0x4d6cf0
extern const VarVt g_bits_vt;     // 0x4d6b70
extern const VarVt g_bits16_vt;   // 0x4d6b30
extern const VarVt g_unorm16_vt;  // 0x4d6e50
extern const VarVt g_choice8_vt;  // 0x4d6e10
extern const VarVt g_choice_vt;   // 0x4d6a70

Var* add_f32(const char* dir, const char* name, void* value);    // 0x1c3a44
Var* add_s32(const char* dir, const char* name, void* value);    // 0x1c326c
Var* add_u32(const char* dir, const char* name, void* value);    // 0x1c3924
Var* add_s16(const char* dir, const char* name, void* value);    // 0x1c314c
Var* add_u16(const char* dir, const char* name, void* value);    // 0x1c3d00
Var* add_s8(const char* dir, const char* name, void* value);     // 0x1c2f74
Var* add_u8(const char* dir, const char* name, void* value);     // 0x1c3060
Var* add_flag(const char* dir, const char* name, void* value);   // 0x1c3484
Var* add_f16(const char* dir, const char* name, void* value);    // 0x1c3dec

void add_object(const char* dir, Object* o);   // 0x1c2940
void string_var_construct(StringVar* v, const char* name, char* buf, u32 size, u32 flag);   // 0x1c3ec4
StringVar* add_string(const char* dir, const char* name, char* buf, u32 size);           // 0x1c401c
StringVar* add_string_flagged(const char* dir, const char* name, char* buf, u32 size);   // 0x1c3f68
Var* add_f32_hashed(const char* dir, u32 hash, void* value);                             // 0x1c2de8
Var* add_choice(const char* dir, const char* name, void* value, const void* names, u32 flags);   // 0x1c338c
void end_group(const char* dir);                                                          // 0x1c2594
void set_handler(Var* v, VarHandler* fn);
s32 bits_get(const void* word, u32 shift, u32 width, u32 bias);                // 0x1c27dc
void bits_set(const void* from, void* word, u32 shift, u32 bias, u32 width);   // 0x1c2840

}
