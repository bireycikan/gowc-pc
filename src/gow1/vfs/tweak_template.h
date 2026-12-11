#pragma once
#include "gow1/vfs/variables.h"
namespace gowc::mem { struct Pool; }

namespace gowc::vfs {

struct TweakTemplate;
struct TweakTemplateVt {
    void (*dtor)(TweakTemplate* self);      // 0x00
    void (*destroy)(TweakTemplate* self);   // 0x04
    void (*slot_08)(TweakTemplate* self);
    void (*slot_0c)(TweakTemplate* self);
    void (*slot_10)(TweakTemplate* self);
    void (*slot_14)(TweakTemplate* self);
    void (*slot_18)(TweakTemplate* self);
};

struct TemplateMember {
    bep<TemplateMember> next;   // 0x00
    bep<TemplateMember> prev;   // 0x04
    bep<Var> var;               // 0x08
    be<u32> offset;             // 0x0c
};

struct Action : Object {
    bfn<void(void*)> fn;        // 0x10
    bep<void> target;           // 0x14
    be<u32> _18;
    be<u32> _1c;
};

static_assert(sizeof(Action) == 0x20);
extern const ObjectVt k_action_base_vt;
extern const ObjectVt k_action_vt;

struct MemberList {
    bep<TemplateMember> next;
    bep<TemplateMember> prev;
};

struct TemplateDir : Dir {
    bep<Action> action;          // 0x24
    bep<TweakTemplate> tmpl;     // 0x28
    bep<Var> ref_num;            // 0x2c
    be<u32> _30;
};
static_assert(sizeof(TemplateDir) == 0x34);
TemplateDir* template_dir_new(Dir* parent, const char* name);

struct TweakTemplate {
    bep<const TweakTemplateVt> vt;   // 0x00
    MemberList members;              // 0x04
    be<u32> _0c;                     // 0x0c
    be<u16> ref_num;                 // 0x10
    char name[0x22];                 // 0x12
    be<u32> _34;
    bep<TemplateDir> dir;            // 0x38
};
static_assert(sizeof(TweakTemplate) == 0x3c);

struct TemplateInstance;
void instance_apply_none(TemplateInstance* self, void* data, s32 n);
struct TemplateInstanceVt {
    void (*dtor)(TemplateInstance* self);                 // 0x00
    void (*destroy)(TemplateInstance* self);              // 0x04
    void (*set_dir)(TemplateInstance* self, Dir* dir);    // 0x08
    void (*apply)(TemplateInstance* self, void* data, s32 n) = instance_apply_none;   // 0x0c
};
struct TemplateInstance {
    bep<const TemplateInstanceVt> vt;   // 0x00
    u8 _04[4];
    bep<void> dir_block;                // 0x08
    bep<mem::Pool> dir_pool;            // 0x0c
    be<u16> uses;                       // 0x10
    be<u16> ref_num;                    // 0x12
};
static_assert(sizeof(TemplateInstance) == 0x14);
void instance_nothing(TemplateInstance*, Dir*);
void template_slot_nothing();
void instance_destruct(TemplateInstance* inst);
extern const TemplateInstanceVt g_template_instance_vt;
s32 template_path_apply(const char* path, void* blob, s32 n);

struct InstanceDir;
struct InstanceDirVt : ObjectVt {
    void (*changed)(InstanceDir* self);   // 0x2c
};
struct InstanceDir : Dir {
    bep<TweakTemplate> tmpl;              // 0x24
    bep<TemplateInstance> instance;       // 0x28
};
static_assert(sizeof(InstanceDir) == 0x2c);
extern const InstanceDirVt k_instance_dir_vt;

InstanceDir* instance_dir_create(const char* path, const char* name, TweakTemplate* t, TemplateInstance* inst,
                                 const InstanceDirVt* vt);
InstanceDir* instance_dir_create(Dir* parent, const char* name, TweakTemplate* t, TemplateInstance* inst,
                                 const InstanceDirVt* vt);
void instance_dir_remove_at(Dir* d, s32 i);
s16 instance_dir_remove(Dir* d, Object* child);
void instance_dir_open(Dir* d);
Object* instance_dir_child(Dir* d, s32 i);
s16 instance_dir_count(Dir* d);
void instance_dir_erase_at(Dir* d, s32 i);
void template_base_destruct(TweakTemplate* t);
void template_base_destroy(TweakTemplate* t);
void instance_dir_destruct(Object* o);
void instance_dir_destroy(Object* o);
void template_bind(TweakTemplate* t, InstanceDir* d, TemplateInstance* inst);

TemplateInstance* template_instance(TweakTemplate* t, u16 ref_num, bool make);
TemplateInstance* template_create_instance(TweakTemplate* t);

void tweak_template_construct(TweakTemplate* t, const char* name);
Var* template_add_f32(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_u16(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_u8(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_s16(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_s32(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_s8(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_f16(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_bits(TweakTemplate* t, u32 hash, const void* base, const void* field, u32 mask);
Var* template_add_bits16(TweakTemplate* t, u32 hash, const void* base, const void* field, u32 mask);
Var* template_add_unorm16(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_choice8(TweakTemplate* t, u32 hash, const void* base, const void* field, const void* list_a,
                          const void* list_b);
Var* template_add_choice(TweakTemplate* t, u32 hash, const void* base, const void* field, const void* list_a,
                         const void* list_b);
Var* template_add_flag(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_u32(TweakTemplate* t, u32 hash, const void* base, const void* field);
Var* template_add_f32_vec(TweakTemplate* t, u32 hash, const void* base, const void* field, u32 mask,
                          const char* letters);
void template_end_group(TweakTemplate* t);
void template_members_clear(TweakTemplate* t);
Var* template_add_string(TweakTemplate* t, u32 hash, const void* base, const void* field, u32 size);
Var* template_add_string_nf(TweakTemplate* t, u32 hash, const void* base, const void* field, u32 size);
void template_add_instance_name(TweakTemplate* t);
TemplateInstance* template_find_named(TweakTemplate* t, const char* name);
void string_var_construct_hashed(StringVar* v, u32 hash, char* buf, u32 size, u32 flag);

}
