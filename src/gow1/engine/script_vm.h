#pragma once
#include "gowc/types.h"

namespace gowc::engine {

enum ScriptType : u32 {
    kScriptFloat = 0,
    kScriptInt = 1,
    kScriptBool = 2,
    kScriptString = 3,
    kScriptNone = 4,
};

struct ScriptVarTable;
struct ScriptVarTableVt {
    void (*slot_00)(ScriptVarTable*);                                   // 0x00
    void (*read)(ScriptVarTable*, u16 index, be<u32>* out);             // 0x04
    void (*write)(ScriptVarTable*, u16 index, u32 value);               // 0x08
    void (*call)(ScriptVarTable*, u16 index, be<u32>* out, be<u32>* stack);   // 0x0c
};
struct ScriptVarTable {
    bep<const ScriptVarTableVt> vt;   // 0x00
};

struct ScriptStack {
    be<u32> v[64];   // 0x000
    u8 t[64];        // 0x100
    s32 n;           // 0x140
};

struct ScriptTables {
    bep<ScriptVarTable> tables[16];   // 0x00
    be<u32> regs[0xf0];               // 0x40
};
GOWC_SIZE(ScriptTables, 0x400);
extern ScriptTables g_script_tables;   // 0x6cf90c

u32 script_eval(be<u32>* code, u32 pc, u32 kind);    // 0x1ad104
void script_code_set(be<u32>* code, u32 block);      // 0x1acdd4

}
