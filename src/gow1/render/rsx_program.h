#pragma once
#include "gowc/types.h"
#include "sdk/ps3std/vector.h"

namespace gowc::render {

struct ProgramBinary {
    u8 _00[8];
    be<u16> ucode_size;   // 0x08
    u8 kind;              // 0x0a
    u8 flags;             // 0x0b
};

struct Program {
    bep<const ProgramBinary> binary;   // 0x00
    bep<const u8> ucode;               // 0x04
    be<u32> default_count;             // 0x08
    bep<const be<u16>> default_regs;   // 0x0c
    bep<const be<f32>> default_values; // 0x10
    be<u32> param_count;               // 0x14
    bep<const u8> params;              // 0x18
    u8 _1c[4];
    bep<const u8> param_regs;          // 0x20
    bep<const char> strings;           // 0x24
    u8 _28[4];
    bep<const u8> param_types;         // 0x2c
};
static_assert(sizeof(Program) == 0x30);

struct VertexConfig {
    be<u16> _00;
    be<u16> instructions;
    be<u16> _04;
    u8 _06, _07;
};
static_assert(sizeof(VertexConfig) == 8);

struct FragmentConfig {
    be<u32> _00;
    be<u32> _04;
    be<u16> _08;
    be<u16> _0a;
    be<u16> _0c;
    u8 _0e[2];
    be<u32> control;
    u8 temp_registers;
    u8 _15[3];
};
static_assert(sizeof(FragmentConfig) == 0x18);

enum : u32 {
    kCgIn = 0x1001, kCgOut = 0x1002, kCgInOut = 0x1003,
    kCgMixed = 0x1004, kCgVarying = 0x1005, kCgUniform = 0x1006, kCgConstant = 0x1007,
};

s32 program_parse(const void* binary, u32 size, Program* p);                 // 0x234140
s32 program_vertex_config(const Program* p, VertexConfig* out);             // 0x2342c0
s32 program_fragment_config(const Program* p, FragmentConfig* out);         // 0x234310
u32 program_kind(const Program* p);                                         // 0x2342b4
s32 program_vertex_input_mask(const Program* p, be<u32>* out);              // 0x23436c
s32 program_vertex_output_mask(const Program* p, be<u32>* out);             // 0x234394
u32 program_ucode_size(const Program* p);                                   // 0x2343bc
const u8* program_ucode(const Program* p);                                  // 0x2343c8
u32 program_default_count(const Program* p);                               // 0x2343d0
void program_default(const Program* p, u32 i, be<u16>* reg, const be<f32>** values);   // 0x2343d8
u32 program_param_count(const Program* p);                                  // 0x234444
void program_param_register(const Program* p, u32 i, be<u16>* reg, const be<f32>** values);   // 0x23444c
void program_param_name(const Program* p, u32 i, char* buf, be<u32>* size); // 0x2346f4
u16 program_param_unit(const Program* p, u32 i);                            // 0x23442c
u32 program_find_param(const Program* p, const char* name);                 // 0x23494c
u16 program_param_type(const Program* p, u32 i);                            // 0x232a60
u16 program_param_resource(const Program* p, u32 i);                        // 0x232a8c
u16 program_param_variability(const Program* p, u32 i);                     // 0x232ab8
u16 program_param_direction(const Program* p, u32 i);                       // 0x232b18
u16 program_param_array_size(const Program* p, u32 i);                      // 0x232b6c
void program_param_fragment_slot(const Program* p, u32 i, be<u16>* out);   // 0x234634
s32 program_binary_size(const ProgramBinary* b);                            // 0x234690
bool program_param_is_array(const Program* p, u32 i);                       // 0x232b98

u32 param_hash(const char* name);   // 0x20e5f0

extern const u32 kCgTypeRegisters[119];
extern const u32 kCgTypeElements[119];

struct VertexParam {
    be<u32> hash;
    be<u32> size;
    be<u32> reg;
    be<u32> _0c;
};
static_assert(sizeof(VertexParam) == 0x10);

void program_vertex_params(const Program* p, ps3std::vector<VertexParam>* out);

}
