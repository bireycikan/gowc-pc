#pragma once
#include "gowc/types.h"
#include "gow1/scream/scream.h"

namespace gowc::snd {

struct DspEffect;

struct FxAllocator {
    fnp<void*(u32 size, u32 align)> alloc;   // 0x00
    fnp<void(void* p)> free;                 // 0x04
};

struct EffectBuffers {
    bep<u8> params;           // 0x00
    be<u32> params_size;      // 0x04
    bep<u8> state;            // 0x08
    be<u32> state_size;       // 0x0c
    be<u32> _10;              // 0x10
    be<u32> _14;              // 0x14
};

struct EffectType {
    bep<EffectType> next;                                       // 0x00
    be<u32> id;                                                 // 0x04
    fnp<DspEffect*(const void* preset, FxAllocator* a)> create;   // 0x08
    bep<FxAllocator> allocator;                                 // 0x0c
    be<u32> spu_code;                                           // 0x10
    be<u32> spu_code_size;                                      // 0x14
};

struct DspEffect {
    bep<DspEffect> next;                                       // 0x00
    be<u32> serial;                                         // 0x04
    bep<FxAllocator> allocator;                             // 0x08
    bep<EffectType> type;                                   // 0x0c
    fnp<s32(DspEffect*)> cb_10;                                // 0x10
    fnp<void(DspEffect*)> destroy;                             // 0x14
    fnp<s32(DspEffect*, EffectBuffers*)> get_buffers;          // 0x18
    fnp<u8(DspEffect*, u32 param, const void* value)> set_param;   // 0x1c
    fnp<u8(DspEffect*, u32 param, void* value)> get_param;         // 0x20
    fnp<void(DspEffect*)> update;                              // 0x24
    fnp<u32(DspEffect*)> preset;                               // 0x28
};
GOWC_OFFSET(DspEffect, preset, 0x28);

struct EffectRegistry {
    be<s32> serial;           // 0x00
    bep<EffectType> types;    // 0x04
    be<u32> _08;
};

struct EffectPlacement {
    be<f32> angle;            // 0x00
    be<f32> spread;           // 0x04
    be<s32> mode;             // 0x08
    be<s32> extra;            // 0x0c
    be<f32> level_a;          // 0x10
    be<f32> level_b;          // 0x14
    be<f32> marker;           // 0x18
    be<u32> _1c;
};

struct FilterParams {
    be<s32> type;             // 0x00
    be<f32> a;                // 0x04
    be<f32> b;                // 0x08
    be<f32> c;                // 0x0c
};

struct FilterBlock {
    be<s32> type[4];          // 0x00
    be<f32> a[4];             // 0x10
    be<f32> b[4];             // 0x20
    be<f32> c[4];             // 0x30
};

struct EffectChain {
    be<u32> count;            // 0x00
    u8 owned[4];              // 0x04
    bep<DspEffect> fx[2];        // 0x08
};
struct Bus {
    bep<Bus> route;           // 0x00
    bep<EffectChain> chain;   // 0x04
};
struct EffectDesc {
    be<u32> type_id;          // 0x00
    be<u32> preset;           // 0x04
    bep<FxAllocator> allocator;   // 0x08
};
struct BusDesc {
    be<s32> route;            // 0x00
    bep<struct EffectDescList> effects;   // 0x04
};
struct EffectDescList {
    be<u32> count;            // 0x00
    bep<EffectDesc> items;    // 0x04
};

extern Bus g_buses[9];
extern EffectChain g_chains[9];

EffectRegistry* effect_registry();
void register_effect_type(EffectRegistry* r, EffectType* t, FxAllocator* a);
DspEffect* create_effect(EffectRegistry* r, u32 type_id, u32 preset, FxAllocator* a);
void destroy_chain(EffectChain* c);
u32 bus_effect(s32 bus, u32 i);
u32 bus_effect_count(s32 bus);
s32 route_bus(s32 bus, s32 to);
s32 set_bus_effect(s32 bus, DspEffect* fx);
void clear_bus_effects();
s32 set_bus_effects(s32 bus, const BusDesc* d);
void reset_buses();

void set_placement(EffectPlacement* p, f32 level_a, f32 level_b, f32 angle, f32 spread, s32 mode, s32 extra);
void place(EffectPlacement* p, f32 angle, f32 spread, s32 mode, s32 extra);
void set_filter(FilterParams* f, f32 a, f32 b, f32 c, s32 type);
void expand_filter(FilterBlock* out, f32 a, f32 b, f32 c, s32 type);
void expand_filter_vsx(FilterBlock* out, f32 a, f32 b, f32 c, s32 type);
s32 apply_gain_shape(const be<s32>* gain, const void* in_obj, const void* out_obj);
void clamp_gains(be<f32>* dst, const be<f32>* src, u32 count);
void clamp_gains_scatter(be<f32>* dst, const be<f32>* src, u32 count, const be<s32>* index);
void fill_gains(f32 value, be<f32>* dst);

inline f32 clamp_max(f32 v, f32 hi) { return (v - hi >= 0.0f) ? hi : v; }
inline f32 clamp_min0(f32 v) { return (v >= 0.0f) ? v : 0.0f; }

}
