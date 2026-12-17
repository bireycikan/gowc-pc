#include "gow1/engine/script_vm.h"

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gow1/engine/object.h"
#include "gow1/game/statics.h"

namespace gowc::engine {

ScriptTables g_script_tables;   // @gow1 006cf90c @gow2 008217fc

namespace {

constexpr u32 kRegTable = 8;

struct Operand {
    u32 table;
    u32 index;
};

u16 le16(const u8* p) { return u16(p[0] | (p[1] << 8)); }
u32 le32(const u8* p) { return u32(p[0]) | (u32(p[1]) << 8) | (u32(p[2]) << 16) | (u32(p[3]) << 24); }

// @gow1 001ace48 @gow2 002a19f4
Operand operand_read(u32* pc) {
    const u16 w = le16(ptr<const u8>(*pc));
    *pc += 2;
    return {u32(w >> 12), u32(w & 0xfff)};
}

void* running_hfsm() { return ptr<void>(u32(game::g_behaviour_setups.current_hfsm)); }

// @gow1 001acfec @gow2 002a1b98
void var_read(u32* pc, be<u32>* out) {
    const Operand o = operand_read(pc);
    if (s32(o.table) < s32(kRegTable)) {
        ScriptVarTable* t = g_script_tables.tables[o.table].get();
        t->vt->read(t, u16(o.index), out);
    } else if (o.table == kRegTable) {
        *out = vcall<u32>(running_hfsm(), 3, u32(u16(o.index)));
    } else {
        *out = u32(g_script_tables.regs[o.index]);
    }
}

// @gow1 001acf08 @gow2 002a1ab4
void var_write(u32* pc, u32 value) {
    const Operand o = operand_read(pc);
    if (s32(o.table) < s32(kRegTable)) {
        ScriptVarTable* t = g_script_tables.tables[o.table].get();
        t->vt->write(t, u16(o.index), value);
    } else if (o.table == kRegTable) {
        vcall<void>(running_hfsm(), 4, u32(u16(o.index)), value);
    } else {
        g_script_tables.regs[o.index] = value;
    }
}

// @gow1 001ace80 @gow2 002a1a2c
void var_call(u32* pc, be<u32>* out, be<u32>* stack) {
    const Operand o = operand_read(pc);
    ScriptVarTable* t = g_script_tables.tables[o.table].get();
    if (!t || !t->vt->call)
        std::fprintf(stderr, "[script] call through table %u (%p) index %u: no call function\n", unsigned(o.table),
                     static_cast<void*>(t), unsigned(o.index));
    t->vt->call(t, u16(o.index), out, stack);
}

f32 as_f(u32 v) {
    f32 f;
    std::memcpy(&f, &v, 4);
    return f;
}
u32 f_bits(f32 f) {
    u32 v;
    std::memcpy(&v, &f, 4);
    return v;
}

struct Stack {
    be<u32> v[64];
    u8 t[64];
    s32 n = 0;

    void push(u32 value, u32 type) {
        v[n] = value;
        t[n] = u8(type);
        ++n;
    }
    void binary(u32 value, u32 type) {
        --n;
        v[n - 1] = value;
        t[n - 1] = u8(type);
    }
    u32 a() const { return u32(v[n - 2]); }
    u32 b() const { return u32(v[n - 1]); }
    f32 fa() const { return as_f(a()); }
    f32 fb() const { return as_f(b()); }
    s32 sa() const { return s32(a()); }
    s32 sb() const { return s32(b()); }
    const char* stra() const { return ptr<const char>(a()); }
    const char* strb() const { return ptr<const char>(b()); }
    void unary(u32 value, u32 type) {
        v[n - 1] = value;
        t[n - 1] = u8(type);
    }
};

static_assert(offsetof(Stack, n) == offsetof(ScriptStack, n) && offsetof(Stack, t) == offsetof(ScriptStack, t),
              "table functions read the stack as a ScriptStack");

}

// @gow1 001acdd4 @gow2 002a1980
void script_code_set(be<u32>* code, u32 block) { *code = block + 2; }

// @gow1 001ad104 @gow2 002a1cb0
u32 script_eval(be<u32>* code, u32 start, u32 kind) {
    Stack s;
    be<u32> scratch = 0;
    u32 pc = start ? start : u32(*code);
    u32 result = 0;
    u32 result_type = kScriptNone;
    for (;;) {
        const u8 op = *ptr<const u8>(pc);
        ++pc;
        if (op > 0x39) break;
        switch (op) {
        case 0:
            scratch = le32(ptr<const u8>(pc));
            pc += 4;
            s.push(u32(scratch), kScriptFloat);
            break;
        case 1:
            scratch = le32(ptr<const u8>(pc));
            pc += 4;
            s.push(u32(scratch), kScriptInt);
            break;
        case 2: case 3: case 4: case 5:
            var_read(&pc, &scratch);
            s.push(u32(scratch), op == 2 ? kScriptFloat : op == 3 ? kScriptInt : op == 4 ? kScriptBool : kScriptString);
            break;
        case 6: case 7: case 8: case 9:
            scratch = s.v[s.n - 1];
            {
                static const bool varlog = std::getenv("GOWC_VARLOG") != nullptr;
                if (varlog) {
                    const u32 opd = le16(ptr<const u8>(pc));
                    std::fprintf(stderr, "varset t%u i%u = %d\n", opd >> 12, opd & 0xfff, s32(u32(scratch)));
                }
            }
            var_write(&pc, u32(scratch));
            break;
        case 10: case 11: case 12: case 13:
            var_call(&pc, &scratch, s.v);
            s.push(u32(scratch), op - 10);
            break;
        case 14:
            s.push(u32(*code) + u32(s32(s16(le16(ptr<const u8>(pc))))), kScriptString);
            pc += 2;
            break;
        case 15: {
            const s16 d = s16(le16(ptr<const u8>(pc)));
            pc += 2;
            --s.n;
            if (u32(s.v[s.n]) == 0) pc += u32(s32(d));
            break;
        }
        case 16:
            pc = pc + 2 + u32(s32(s16(le16(ptr<const u8>(pc)))));
            break;
        case 17: s.push(1, kScriptBool); break;
        case 18: s.push(0, kScriptBool); break;
        case 19: s.unary(u32(-s32(s.b())), kScriptInt); break;
        case 20: s.unary(f_bits(-s.fb()), kScriptFloat); break;
        case 21: s.binary(s.b() + s.a(), kScriptInt); break;
        case 22: s.binary(f_bits(s.fb() + s.fa()), kScriptFloat); break;
        case 23: s.binary(s.a() - s.b(), kScriptInt); break;
        case 24: s.binary(f_bits(s.fa() - s.fb()), kScriptFloat); break;
        case 25: s.binary(s.b() * s.a(), kScriptInt); break;
        case 26: s.binary(f_bits(s.fb() * s.fa()), kScriptFloat); break;
        case 27: s.binary(s.sb() == 0 ? 0u : u32(s.sa() / s.sb()), kScriptInt); break;
        case 28: s.binary(s.fb() == 0.0f ? 0u : f_bits(s.fa() / s.fb()), kScriptFloat); break;
        case 29: s.binary(s.sb() == 0 ? 0u : u32(s.sa() - (s.sa() / s.sb()) * s.sb()), kScriptInt); break;
        case 30: s.unary(s.b() != 0 ? f_bits(1.0f) : 0u, kScriptFloat); break;
        case 31: s.unary(s.b() != 0 ? 1u : 0u, kScriptInt); break;
        case 32: s.unary(s.fb() != 0.0f ? 1u : 0u, kScriptBool); break;
        case 33: s.unary(u32(s32(s.fb())), kScriptInt); break;
        case 34: s.unary(s.b() != 0 ? 1u : 0u, kScriptBool); break;
        case 35: s.unary(f_bits(f32(s.sb())), kScriptFloat); break;
        case 36: s.unary(s.b() == 0 ? 1u : 0u, kScriptBool); break;
        case 37: s.binary(s.a() != 0 && s.b() != 0 ? 1u : 0u, kScriptBool); break;
        case 38: s.binary((s.a() | s.b()) != 0 ? 1u : 0u, kScriptBool); break;
        case 39: s.binary((s.a() != 0) != (s.b() != 0) ? 1u : 0u, kScriptBool); break;
        case 40: s.binary(s.sa() < s.sb() ? 1u : 0u, kScriptBool); break;
        case 41: s.binary(s.fa() < s.fb() ? 1u : 0u, kScriptBool); break;
        case 42: s.binary(std::strcmp(s.stra(), s.strb()) < 0 ? 1u : 0u, kScriptBool); break;
        case 43: s.binary(s.sa() <= s.sb() ? 1u : 0u, kScriptBool); break;
        case 44: s.binary(s.fa() <= s.fb() ? 1u : 0u, kScriptBool); break;
        case 45: s.binary(std::strcmp(s.stra(), s.strb()) <= 0 ? 1u : 0u, kScriptBool); break;
        case 46: s.binary(s.sa() > s.sb() ? 1u : 0u, kScriptBool); break;
        case 47: s.binary(s.fa() > s.fb() ? 1u : 0u, kScriptBool); break;
        case 48: s.binary(std::strcmp(s.stra(), s.strb()) > 0 ? 1u : 0u, kScriptBool); break;
        case 49: s.binary(s.sa() >= s.sb() ? 1u : 0u, kScriptBool); break;
        case 50: s.binary(s.fa() >= s.fb() ? 1u : 0u, kScriptBool); break;
        case 51: s.binary(std::strcmp(s.stra(), s.strb()) >= 0 ? 1u : 0u, kScriptBool); break;
        case 52: case 54: s.binary(s.a() == s.b() ? 1u : 0u, kScriptBool); break;
        case 53: s.binary(s.fa() == s.fb() ? 1u : 0u, kScriptBool); break;
        case 55: s.binary(std::strcmp(s.stra(), s.strb()) == 0 ? 1u : 0u, kScriptBool); break;
        case 56:
            --s.n;
            result = u32(s.v[s.n]);
            result_type = s.t[s.n];
            break;
        case 57: {
            const be<u32> v = s.v[s.n - 1];
            const u8 t = s.t[s.n - 1];
            s.v[s.n - 1] = s.v[s.n - 2];
            s.t[s.n - 1] = s.t[s.n - 2];
            s.v[s.n - 2] = v;
            s.t[s.n - 2] = t;
            break;
        }
        }
    }
    if (kind == result_type) return result;
    switch (kind) {
    case kScriptFloat: return f_bits(f32(s32(result)));
    case kScriptInt: return result_type == kScriptFloat ? u32(s32(as_f(result))) : result;
    case kScriptBool:
        if (result_type == kScriptFloat) return as_f(result) != 0.0f ? 1u : 0u;
        return result != 0 ? 1u : 0u;
    case kScriptString: return result;
    default: return 0;
    }
}

}
