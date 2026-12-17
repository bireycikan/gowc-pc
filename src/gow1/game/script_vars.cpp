#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "gow1/engine/script_vm.h"
#include "gow1/game/script_handlers.h"
#include "gow1/harness/harness_gow1.h"

namespace gowc::game {

void pending_add(LevelScriptObj* o, s32 priority);
u32 handler_instance_kept(LevelScriptObj* o);

namespace {

ScriptVariables& sv() { return g_script_variables; }

VisitedRecord& record_of_running() {
    auto* o = reinterpret_cast<LevelScriptObj*>(sv().eval_obj.get());
    return g_visited_records[s16(o->record)];
}

u32 eval(LevelScriptObj* o, ScriptParam& p, u32 kind) {
    if (s32(p.code) != -1) {
        sv().eval_obj = reinterpret_cast<ScriptObj*>(o);
        p.value = engine::script_eval(&o->code, u32(o->code) + u32(s32(p.code)), kind);
    }
    return u32(p.value);
}

struct DeclareParams {
    ScriptParam priority;   // 0xa8
    ScriptParam init[16];   // 0xb0
};
DeclareParams& declare_params(LevelScriptObj* o) { return *reinterpret_cast<DeclareParams*>(o + 1); }

}

// @gow1 00018538
void global_reserve(VisitedRecord* r, s32 first, s32 count) {
    if (s32(r->words[5]) == 0) r->words[4] = u32(sv().global_next);
    if (first + count <= s32(r->words[5])) return;
    r->words[5] = u32(first + count);
    sv().global_next = count + first + s32(r->words[4]);
}

// @gow1 00019520
void level_reserve(VisitedRecord* r, s32 first, s32 count) {
    if (s32(r->words[7]) == 0) r->words[6] = u32(sv().level_next);
    if (s32(r->words[7]) < first + count) {
        r->words[7] = u32(first + count);
        sv().level_next = count + first + s32(r->words[6]);
        if (0x4ff < s32(sv().level_next)) std::puts("Too many LevelData variables!");
    }
}

// @gow1 0001959c
void global_declare(VisitedRecord* r, s32 index, const char* name, u8 type) {
    be<s16>& slot = sv().global_index[index + s32(r->words[4])];
    if (s16(slot) >= 0) return;
    u32 strings = 0;
    for (u32 i = 0;; ++i) {
        if (i >= 0x80) {
            std::puts("Too many GlobalData variables!");
            return;
        }
        GlobalVar& g = sv().globals[i];
        if (g.name[0] == 0) {
            std::strcpy(g.name, name);
            g.type = type;
            if (type == engine::kScriptString) g.value = strings << 4;
            sv().global_count = s32(sv().global_count) + 1;
            slot = s16(i);
            return;
        }
        if (std::strcmp(g.name, name) == 0) {
            slot = s16(i);
            return;
        }
        if (g.type == engine::kScriptString) ++strings;
        if (i + 1 >= 0x80) std::puts("Too many GlobalData variables!");
    }
}

// @gow1 00018648
void level_declare(VisitedRecord* r, s32 index, const char* name, u8 type) {
    sv().levels[index + s32(r->words[6])].name_type = (addr_of(name) << 2) | (type & 3);
}

// @gow1 00018578
void global_defaults_set(u32 on) { sv().global_defaults = on; }

// @gow1 00018584
GlobalVar* global_var(u32 index) {
    return &sv().globals[s16(sv().global_index[index + u32(record_of_running().words[4])])];
}

// @gow1 00018678
LevelVar* level_var(u32 index) { return &sv().levels[index + u32(record_of_running().words[6])]; }

// @gow1 000185dc
void global_data_read(engine::ScriptVarTable*, u16 index, be<u32>* out) {
    GlobalVar* g = global_var(index);
    if (g->type != engine::kScriptString) {
        *out = u32(g->value);
        return;
    }
    *out = addr_of(&sv().global_strings[0][0] + u32(g->value));
}

// @gow1 0001af10
void global_data_write(engine::ScriptVarTable*, u16 index, u32 value) {
    GlobalVar* g = global_var(index);
    if (u32(sv().global_defaults) != 0) {
        if (g->has_initial) return;
        if (g->type != engine::kScriptString) g->initial = value;
        g->has_initial = 1;
    }
    if (g->type == engine::kScriptString) {
        char* base = &sv().global_strings[0][0];
        if (value == 0) {
            g->value = 0;
        } else {
            std::strncpy(base + u32(g->value), ptr<const char>(value), 0xf);
        }
        base[u32(g->value) + 0xf] = 0;
        return;
    }
    g->value = value;
}

// @gow1 000186b4 @gow2-open 000178ac
void level_data_read(engine::ScriptVarTable*, u16 index, be<u32>* out) {
    *out = u32(level_var(index)->value);
    const bool varget = harness::g_var_var_log.get() != 0;
    if (varget) {
        static u32 seen[0x500];
        static bool init = false;
        if (!init) {
            for (u32& v : seen) v = 0xdeadbeefu;
            init = true;
        }
        const u32 slot = index + u32(record_of_running().words[6]);
        if (slot < 0x500 && seen[slot] != u32(*out)) {
            seen[slot] = u32(*out);
            std::fprintf(stderr, "varget LD slot %u (i%u + %u) = %d\n", slot, u32(index), slot - index, s32(u32(*out)));
        }
    }
}

// @gow1 0001bd04 @gow2-open 0001b684
void level_data_write(engine::ScriptVarTable*, u16 index, u32 value) {
    level_var(index)->value = value;
    const bool varget = harness::g_var_var_log.get() != 0;
    if (varget)
        std::fprintf(stderr, "varput LD slot %u (i%u) = %d\n", u32(index) + u32(record_of_running().words[6]), u32(index),
                     s32(value));
}

// @gow1 0034d880
void var_table_no_call(engine::ScriptVarTable*, u16, be<u32>*, be<u32>*) {}

namespace {

template <typename Declare>
void declare_all(LevelScriptObj* o, Declare declare) {
    const s16 first = s16(u16(o->rec_4a));
    const u16 count = u16(o->rec_4c);
    auto* p = ptr<const u8>(u32(g_script_entity_lists.handler_strings));
    if (!p || count == 0) return;
    VisitedRecord* r = &g_visited_records[s16(o->record)];
    for (u32 i = 0; i < count; ++i) {
        const char* name = reinterpret_cast<const char*>(p + 1);
        declare(r, first + s32(i), name, p[0]);
        p = reinterpret_cast<const u8*>(name) + std::strlen(name) + 1;
    }
}

void run_inits(LevelScriptObj* o) {
    DeclareParams& d = declare_params(o);
    for (auto& p : d.init) eval(o, p, engine::kScriptNone);
}

}

// @gow1 0001db40
void level_data_message(LevelScriptObj* o, void*, s32 what) {
    if (what == 0) {
        level_reserve(&g_visited_records[s16(o->record)], s16(u16(o->rec_4a)), u16(o->rec_4c));
        declare_all(o, level_declare);
        pending_add(o, s32(eval(o, declare_params(o).priority, engine::kScriptInt)) + 1000);
        return;
    }
    if (what == 1 && handler_instance_kept(o) != 0) run_inits(o);
}

// @gow1 0001dd90
void global_data_message(LevelScriptObj* o, void*, s32 what) {
    if (what == 0) {
        global_reserve(&g_visited_records[s16(o->record)], s16(u16(o->rec_4a)), u16(o->rec_4c));
        declare_all(o, global_declare);
        pending_add(o, s32(eval(o, declare_params(o).priority, engine::kScriptInt)));
        return;
    }
    if (what == 1 && handler_instance_kept(o) != 0) {
        global_defaults_set(1);
        run_inits(o);
        global_defaults_set(0);
    }
}

}
