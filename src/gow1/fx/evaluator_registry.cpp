#include "sdk/cxxrt.h"
#include "gow1/fx/sound_params.h"
#include "gow1/fx/fx_factories.h"
#include "gowc/types.h"
#include "sdk/ps3std/tree.h"
#include "gow1/render/dinkum_tree.h"
#include "gow1/mem/heap.h"

namespace gowc::fx {

struct CveSplineVector; struct CceSplineColor; struct CudeBranch2; struct CudeFloat; struct CudeString;
CveSplineVector* cve_spline_vector_create(void* a, u32 key, void* b);   // 0x286fa4
CceSplineColor* cce_spline_color_create(void* a, u32 key, void* b);     // 0x2870b0
CudeBranch2* cude_branch2_create(void* reader, u32 key, void* factories);   // 0x2a31d4
CudeFloat* cude_float_create(void* reader, u32 key, void* factories);       // 0x2a34c4
CudeString* cude_string_create(void* reader, u32 key, void* factories);     // 0x2a3a78

using EvaluatorFn = void();
using EvaluatorMap = ps3std::Map<be<u32>, bfn<EvaluatorFn>>;
GOWC_SIZE(EvaluatorMap, 12);

struct EvaluatorRegistryVt { void (*slot[10])(); };
struct EvaluatorRegistry {
    bep<const EvaluatorRegistryVt> vt;   // 0x00
    EvaluatorMap maps[8];                // 0x04
};
GOWC_SIZE(EvaluatorRegistry, 0x64);

struct EvaluatorRegistrar {
    bep<EvaluatorMap> map;
    be<u32> key;
};
GOWC_SIZE(EvaluatorRegistrar, 8);

}

extern "C" gowc::fx::EvaluatorRegistry g_00810380;
extern "C" gowc::fx::EvaluatorRegistrar g_008103e4[69];

namespace gowc::fx {

void registry_derived_dtor(void* self);
void registry_derived_destroy(void* self);
void registry_base_dtor(void* self);
void registry_base_destroy(void* self);

// @gow1 004d9408 @gow2 005140c8
const EvaluatorRegistryVt g_evaluator_registry_vt = {{
    reinterpret_cast<void (*)()>(registry_derived_dtor), reinterpret_cast<void (*)()>(registry_derived_destroy),
    reinterpret_cast<void (*)()>(::gowc::sound::param_registry_create7),
    reinterpret_cast<void (*)()>(::gowc::sound::param_registry_create6),
    reinterpret_cast<void (*)()>(::gowc::sound::param_registry_create5),
    reinterpret_cast<void (*)()>(::gowc::sound::param_registry_create4),
    reinterpret_cast<void (*)()>(::gowc::sound::param_registry_create3),
    reinterpret_cast<void (*)()>(::gowc::sound::param_registry_create2),
    reinterpret_cast<void (*)()>(::gowc::sound::param_registry_create0),
    reinterpret_cast<void (*)()>(::gowc::sound::param_registry_create1),
}};
// @gow1 004d9438 @gow2 005140f8
const EvaluatorRegistryVt g_evaluator_registry_base_vt = {{
    reinterpret_cast<void (*)()>(registry_base_dtor), reinterpret_cast<void (*)()>(registry_base_destroy),
    sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called,
    sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called, sdk::pure_virtual_called,
}};

// @gow1 004085bc @gow2 003e37dc
void registry_base_dtor(void* self) { static_cast<EvaluatorRegistry*>(self)->vt = &g_evaluator_registry_base_vt; }
// @gow1 0040858c @gow2 003e37ac
void registry_base_destroy(void* self) {
    static_cast<EvaluatorRegistry*>(self)->vt = &g_evaluator_registry_base_vt;
    mem::free_checked(self);
}
// @gow1 004085c8 @gow2 003e37e8
void registry_derived_dtor(void* self) { static_cast<EvaluatorRegistry*>(self)->vt = &g_evaluator_registry_base_vt; }
// @gow1 004085e0 @gow2 003e3800
void registry_derived_destroy(void* self) {
    static_cast<EvaluatorRegistry*>(self)->vt = &g_evaluator_registry_base_vt;
    mem::free_checked(self);
}

// @lib gow1 002bcdf0 @lib gow1 002bce70 map @lib gow2 001dd6c0 @lib gow2 001dd640 map
static void map_construct(EvaluatorMap* m) { m->construct(); }
// @lib gow1 002bcef0 @lib gow1 002bd070 map @lib gow2 001dd8c0 @lib gow2 001dd740 map
static void map_destruct(EvaluatorMap* m) { m->destruct(); }
// @lib gow1 002bcfb4 @lib gow1 002bd384 map @lib gow2 001ddbd4 @lib gow2 001dd804 map

// @gow1 00408720 @gow2 003e3a58
void evaluator_map_erase_subtree(EvaluatorMap* m, EvaluatorMap::Node* n) { m->erase_subtree(n); }
// @gow1 004089f0 @gow2 003e3d28
void evaluator_map_erase(EvaluatorMap::Node** out, EvaluatorMap* m, EvaluatorMap::Node* where) {
    *out = render::dinkum::tree_erase_checked(m, where);
}
// @gow1 00409658 @gow2 003e4990
void evaluator_map_insert_at(EvaluatorMap::Node** out, EvaluatorMap* m, bool addleft, EvaluatorMap::Node* where,
                             const ps3std::MapPair<be<u32>, bfn<EvaluatorFn>>* value) {
    *out = m->insert_at(addleft, where, *value);
}

// @gow1 002bcd30 @gow2 001dd580
void* evaluator_map_create(EvaluatorMap* map, u32 key, void* a, void* b, void* c) {
    if (key == 0) return nullptr;
    auto* n = map->find(key);
    if (!n || n->isnil || u32(n->value.first) != key) return nullptr;
    using Fn = void* (*)(void*, void*, void*);
    auto* fn = reinterpret_cast<Fn>(reinterpret_cast<void*>(n->value.second.get()));
    return fn(a, b, c);
}

// @gow1 002bda04 @gow2 001de254 @gow1 002bda28 @gow2 001de278
static void registrar_construct(EvaluatorRegistrar* r, EvaluatorMap* map, u32 key, EvaluatorFn* fn) {
    r->key = key;
    r->map = map;
    // @lib gow1 002bd500 map @lib gow2 001ddd50 map
    ps3std::MapPair<be<u32>, bfn<EvaluatorFn>> v;
    v.first = key;
    v.second = nullptr;
    map->insert_unique(v)->value.second = fn;
}
// @gow1 002bd440 @gow2 001ddc90
static void registrar_destruct(EvaluatorRegistrar* r) { r->map->erase_key(r->key); }

namespace {
struct Registration { u8 map; u32 key; EvaluatorFn* fn; };
const Registration kRegistrations[69] = {
    {7, 0x8138f4e0, reinterpret_cast<EvaluatorFn*>(cfe_initial_random_create)},
    {7, 0xe59b23f7, reinterpret_cast<EvaluatorFn*>(cfe_random_create)},
    {7, 0x58c7ba28, reinterpret_cast<EvaluatorFn*>(cfe_const_create)},
    {7, 0x275039a8, reinterpret_cast<EvaluatorFn*>(cfe_time_provider_create)},
    {7, 0x1bb90d00, reinterpret_cast<EvaluatorFn*>(cfe_spline_float_create)},
    {7, 0xb000b63f, reinterpret_cast<EvaluatorFn*>(cfe_pulse_create)},
    {7, 0xdb257918, reinterpret_cast<EvaluatorFn*>(cfe_sample_and_hold_create)},
    {7, 0xf4f1c8f0, reinterpret_cast<EvaluatorFn*>(cfe_math_operator_create)},
    {7, 0xa41ac064, reinterpret_cast<EvaluatorFn*>(cfe_initial_random_s_create)},
    {7, 0x27ade674, reinterpret_cast<EvaluatorFn*>(cfe_random_s_create)},
    {7, 0xf622efc3, reinterpret_cast<EvaluatorFn*>(cfe_initial_random_v_create)},
    {7, 0x7595c9d3, reinterpret_cast<EvaluatorFn*>(cfe_random_v_create)},
    {7, 0x060aab0d, reinterpret_cast<EvaluatorFn*>(cfe_initial_random_vs_create)},
    {7, 0x1b3e0c4f, reinterpret_cast<EvaluatorFn*>(cfe_random_vs_create)},
    {7, 0x95da8627, reinterpret_cast<EvaluatorFn*>(cfe_initial_gaussian_random_s_create)},
    {7, 0xb4855225, reinterpret_cast<EvaluatorFn*>(cfe_gaussian_random_s_create)},
    {7, 0x2ff0584e, reinterpret_cast<EvaluatorFn*>(cfe_initial_gaussian_random_create)},
    {7, 0xc4d0ef7a, reinterpret_cast<EvaluatorFn*>(cfe_gaussian_random_create)},
    {7, 0x84659304, reinterpret_cast<EvaluatorFn*>(cfe_keep_initial_create)},
    {7, 0xe4f12dcb, reinterpret_cast<EvaluatorFn*>(cfe_time_provider_ex_create)},
    {7, 0x4ba4f69f, reinterpret_cast<EvaluatorFn*>(cfe_sin_create)},
    {7, 0x2d4e1ec3, reinterpret_cast<EvaluatorFn*>(cfe_spline_cr3_create)},
    {7, 0xe8e9204d, reinterpret_cast<EvaluatorFn*>(cfe_spline_cr4_create)},
    {7, 0x639eba9c, reinterpret_cast<EvaluatorFn*>(cfe_initial_random_binary_create)},
    {7, 0x5698fee1, reinterpret_cast<EvaluatorFn*>(cfe_random_binary_create)},
    {7, 0x77796f8c, reinterpret_cast<EvaluatorFn*>(cfe_clamp_min_max_create)},
    {6, 0x63ebd56a, reinterpret_cast<EvaluatorFn*>(cbe_convert_float_to_bool_create)},
    {5, 0xae2fe58e, reinterpret_cast<EvaluatorFn*>(cve_const_create)},
    {5, 0x50be592d, reinterpret_cast<EvaluatorFn*>(cve_build_vector_create)},
    {5, 0xb8fe7652, reinterpret_cast<EvaluatorFn*>(cve_random_create)},
    {5, 0x3b495042, reinterpret_cast<EvaluatorFn*>(cve_initial_random_create)},
    {5, 0x7b3b15f6, reinterpret_cast<EvaluatorFn*>(cve_circle_create)},
    {5, 0x825826e8, reinterpret_cast<EvaluatorFn*>(cve_circle_tangent_create)},
    {5, 0x9bd933c3, reinterpret_cast<EvaluatorFn*>(cve_spline_vector_create)},
    {5, 0x887537e1, reinterpret_cast<EvaluatorFn*>(cve_sample_and_hold_create)},
    {5, 0x029582bf, reinterpret_cast<EvaluatorFn*>(cve_build_from_float_create)},
    {4, 0xf734ac54, reinterpret_cast<EvaluatorFn*>(cce_const_create)},
    {4, 0xeeb9d6e9, reinterpret_cast<EvaluatorFn*>(cce_build_color_rgba_create)},
    {4, 0x809a4adc, reinterpret_cast<EvaluatorFn*>(cce_initial_random_hsvs_create)},
    {4, 0xb44fb946, reinterpret_cast<EvaluatorFn*>(cce_scale_rgba_create)},
    {4, 0x218f68f5, reinterpret_cast<EvaluatorFn*>(cce_scale_ia_create)},
    {4, 0x5b02de8c, reinterpret_cast<EvaluatorFn*>(cce_math_operator_create)},
    {4, 0xb44a1b7c, reinterpret_cast<EvaluatorFn*>(cce_spline_color_create)},
    {4, 0x2b968578, reinterpret_cast<EvaluatorFn*>(cce_keep_initial_create)},
    {4, 0xe49cbdeb, reinterpret_cast<EvaluatorFn*>(cce_build_color_hsva_create)},
    {4, 0x82bd08bf, reinterpret_cast<EvaluatorFn*>(cce_spline_cr3_create)},
    {4, 0x471a3631, reinterpret_cast<EvaluatorFn*>(cce_spline_cr4_create)},
    {3, 0x103abdfe, reinterpret_cast<EvaluatorFn*>(cmpve_wind_create)},
    {3, 0xf121806a, reinterpret_cast<EvaluatorFn*>(cmpve_gravity_create)},
    {3, 0x6ab7de9b, reinterpret_cast<EvaluatorFn*>(cmpve_swirl_create)},
    {3, 0xf2204526, reinterpret_cast<EvaluatorFn*>(cmpve_turbulence_create)},
    {3, 0x45440ae0, reinterpret_cast<EvaluatorFn*>(cmpve_attractor_create)},
    {3, 0x44fb1d59, reinterpret_cast<EvaluatorFn*>(cmpve_velocity_damp_create)},
    {2, 0xba288e1c, reinterpret_cast<EvaluatorFn*>(cepve_sphere_create)},
    {2, 0x179b6e78, reinterpret_cast<EvaluatorFn*>(cepve_angle_sphere_create)},
    {2, 0x409a437a, reinterpret_cast<EvaluatorFn*>(cepve_simple_create)},
    {2, 0x6edecc96, reinterpret_cast<EvaluatorFn*>(cepve_disc_create)},
    {7, 0xe0b17143, reinterpret_cast<EvaluatorFn*>(cfe_range_scale_create)},
    {7, 0x879cb96a, reinterpret_cast<EvaluatorFn*>(cfe_follow_value_create)},
    {7, 0xf4db3ba2, reinterpret_cast<EvaluatorFn*>(cfe_smooth_step_create)},
    {4, 0xd07a7e67, reinterpret_cast<EvaluatorFn*>(cce_interpolate_speed_create)},
    {5, 0x268b891a, reinterpret_cast<EvaluatorFn*>(cve_math_operator_create)},
    {7, 0xd2096b0d, reinterpret_cast<EvaluatorFn*>(cfe_accumulate_create)},
    {0, 0xabc24ca4, reinterpret_cast<EvaluatorFn*>(cude_float_create)},
    {0, 0x864bf971, reinterpret_cast<EvaluatorFn*>(cude_string_create)},
    {0, 0xb4d0a522, reinterpret_cast<EvaluatorFn*>(cude_branch2_create)},
    {5, 0x2bd6c203, reinterpret_cast<EvaluatorFn*>(cve_gaussian_random_create)},
    {7, 0x885478a7, reinterpret_cast<EvaluatorFn*>(cfe_timestep_create)},
    {7, 0xc2d64126, reinterpret_cast<EvaluatorFn*>(cfe_distance_create)},
};
}

// @gow1 00285d78 @gow2 001a65c8
static void registry_init_and_destruction(int initialize, int priority) {
    EvaluatorRegistry& reg = g_00810380;
    if (initialize == 1) {
        if (priority != 0xffff) return;
        for (int i = 7; i >= 0; --i) map_construct(&reg.maps[i]);
        reg.vt = &g_evaluator_registry_vt;
        for (int i = 0; i < 69; ++i) {
            const Registration& r = kRegistrations[i];
            registrar_construct(&g_008103e4[i], &reg.maps[r.map], r.key, r.fn);
        }
    } else if (initialize == 0 && priority == 0xffff) {
        for (int i = 68; i >= 0; --i) registrar_destruct(&g_008103e4[i]);
        reg.vt = &g_evaluator_registry_base_vt;
        for (int i = 0; i < 8; ++i) map_destruct(&reg.maps[i]);
    }
}
// @gow1 00286a60 @gow2 001a72b0
void evaluator_registry_static_init() { registry_init_and_destruction(1, 0xffff); }
// @gow1 00286a50 @gow2 001a72a0
void evaluator_registry_static_term() { registry_init_and_destruction(0, 0xffff); }

}
