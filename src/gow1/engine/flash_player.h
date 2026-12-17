#pragma once
#include "gowc/types.h"
#include "gow1/engine/object.h"

namespace gowc::mem { struct Pool; }

namespace gowc::engine {

struct FlpMovie;
struct FlashSprite;
struct FlashAction;

struct FlashVarSource {
    bep<const void> vt;            // 0x00
    bep<const char> prefix;        // 0x04
    be<u32> prefix_len;            // 0x08
    be<u32> _0c;                   // 0x0c
    bep<FlashVarSource> next;      // 0x10
};
GOWC_SIZE(FlashVarSource, 0x14);

struct FlashStackEntry {
    be<u16> type;                  // 0x00
    be<u16> off;                   // 0x02
};
struct FlashStack {
    FlashStackEntry e[0x100];      // 0x000
    u8 data[0x800];                // 0x400
    be<s32> count;                 // 0xc00
    be<u32> top;                   // 0xc04
};
GOWC_SIZE(FlashStack, 0xc08);

struct FlashPlayer {
    Mat4 m0;                       // 0x000
    Mat4 m1;                       // 0x040
    Mat4 m2;                       // 0x080
    be<u16> cx[4];                 // 0x0c0
    FlashStack stack;              // 0x0c8
    bep<FlpMovie> movie;           // 0xcd0
    bep<FlashSprite> root;         // 0xcd4
    bep<FlashAction> actions;      // 0xcd8
    bep<FlashAction> actions_tail; // 0xcdc
    bep<FlashVarSource> sources;   // 0xce0
    bep<Obj> model;                // 0xce4
    bep<void> view;                // 0xce8
    be<u32> packet;                // 0xcec
    be<u32> start_ms;              // 0xcf0
    be<u32> _cf4;                  // 0xcf4
    be<u32> _cf8;                  // 0xcf8
    be<u32> same_frame;            // 0xcfc
    be<u32> redraw;                // 0xd00
    be<s32> frame;                 // 0xd04
    be<u32> ticks;                 // 0xd08
    be<s32> start;                 // 0xd0c
    be<u32> pad[2];                // 0xd10
    be<u32> pressed0, released0;   // 0xd18
    be<u32> pressed1, released1;   // 0xd20
    be<u16> _d28[4];               // 0xd28
    be<u32> _d30;                  // 0xd30
    be<u32> _d34;                  // 0xd34
};
GOWC_OFFSET(FlashPlayer, cx, 0xc0);
GOWC_OFFSET(FlashPlayer, movie, 0xcd0);
GOWC_OFFSET(FlashPlayer, stack, 0xc8);
GOWC_OFFSET(FlashPlayer, redraw, 0xd00);
GOWC_SIZE(FlashPlayer, 0xd38);

struct FlashPlace {
    be<u16> frame;     // 0x00
    be<u16> chr;       // 0x02
    be<u16> matrix;    // 0x04
    be<u16> cxform;    // 0x06
    be<u16> name;      // 0x08
};
GOWC_SIZE(FlashPlace, 0x0a);

struct FlashTrack {
    be<u16> depth;                 // 0x00
    be<u16> count;                 // 0x02
    bep<const FlashPlace> places;  // 0x04
};
GOWC_SIZE(FlashTrack, 0x08);

struct FlashFrameActions {
    be<u16> frame;                 // 0x00
    be<u16> count;                 // 0x02
    bep<u8> list;                  // 0x04
    be<u16> label;                 // 0x08
    be<u16> _0a;                   // 0x0a
};
GOWC_SIZE(FlashFrameActions, 0x0c);

struct FlashSpriteDef {
    be<u16> frames;                // 0x00
    be<u16> depths;                // 0x02
    be<u16> labels;                // 0x04
    be<u16> _06;
    be<u32> _08, _0c;              // 0x08
    bep<const FlashTrack> tracks;  // 0x10
    bep<const FlashFrameActions> actions;   // 0x14
};
GOWC_SIZE(FlashSpriteDef, 0x18);

struct FlashObj {
    bep<const void> vt;            // 0x00
    bep<FlashObj> parent;          // 0x04
};
GOWC_SIZE(FlashObj, 0x08);

struct FlashSlot {
    bep<FlashObj> obj;             // 0x00
    bep<const FlashPlace> place;   // 0x04
};
GOWC_SIZE(FlashSlot, 0x08);

struct FlashSprite : FlashObj {
    bep<const char> name;          // 0x08
    be<u32> playing;               // 0x0c
    be<s32> frame;                 // 0x10
    be<s32> next;                  // 0x14
    be<u32> cmd;                   // 0x18
    bep<const FlashSpriteDef> def; // 0x1c
    bep<FlashPlayer> player;       // 0x20
    bep<void> vars;                // 0x24
    bep<FlashSlot> slots;          // 0x28
    be<u32> _2c;                   // 0x2c
    be<f32> _30;                   // 0x30
    be<u32> visible;               // 0x34
    be<f32> x, y;                  // 0x38
    be<f32> xscale, yscale;        // 0x40
    be<f32> _48, _4c;              // 0x48
    be<f32> alpha;                 // 0x50
    be<f32> rotation;              // 0x54
};
GOWC_SIZE(FlashSprite, 0x58);

struct FlashAction {
    bep<u8> code;                  // 0x00
    bep<FlashObj> obj;             // 0x04
    bep<FlashAction> next;         // 0x08
};
GOWC_SIZE(FlashAction, 0x0c);

struct FlashInst : WorldNode {
    be<f32> color[4];              // 0xb0
    be<u64> bits_c0;               // 0xc0
    be<u64> bits_c8;               // 0xc8
    bep<void> class8;              // 0xd0
    be<u32> sounds;                // 0xd4
    be<u32> mask;                  // 0xd8
    bep<FlashPlayer> player;       // 0xdc
    bep<FlashSprite> objs[4];      // 0xe0
};
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
GOWC_OFFSET(FlashInst, player, 0xdc);
#pragma clang diagnostic pop
GOWC_SIZE(FlashInst, 0xf0);

struct FlashPoolSlot {
    be<u32> elem_size;             // 0x00
    be<u32> count;                 // 0x04
    bep<mem::Pool> pool;           // 0x08
};
GOWC_SIZE(FlashPoolSlot, 0xc);
extern FlashPoolSlot g_flash_pools[5];   // 0x52b498

void* flash_alloc(u32 size);                                               // 0x17b9d8
void flash_free(void* p);                                                  // 0x17b878
void flash_player_set_source(FlashPlayer* p, const char* prefix, FlashVarSource* src);   // 0x174524
u8* flash_sprite_find_in(FlashPlayer* p, u8* sprite, const char* name);    // 0x180acc
u8* flash_sprite_find(FlashPlayer* p, const char* name);                   // 0x180c78
u8* flash_button_find(FlashPlayer* p, const char* sprite_name);            // 0x180d74
const char* flash_inst_model_name(FlashInst* f);                           // 0x17b244
void flash_inst_set_model(FlashInst* f, Obj* model);                       // 0x17b22c
void flash_inst_set_source(FlashInst* f, const char* prefix, FlashVarSource* src);       // 0x181390
Obj* flash_inst_model(FlashInst* f);                                      // 0x17b238
void flash_inst_stop(FlashInst* f);                                        // 0x181e50
FlashInst* flash_inst_start(const char* name);                             // 0x181c9c
void flash_inst_construct(FlashInst* f, const ObjDef* def);                // 0x182db0
ObjHdr* flash_inst_make(ObjClass* c, const ObjDef* def);                   // 0x183080
void flash_inst_release(FlashInst* f);                                     // 0x182024
void flash_inst_free(ObjClass* c, ObjHdr* o);                              // 0x182124

struct FlashVar {
    bep<char> name;                // 0x00
    bep<char> value;               // 0x04
    bep<FlashVar> next;            // 0x08
};

u32 flash_clock();

void flash_run_action(u8* code, FlashObj* o);                             // 0x175c04
void flash_value_free(void* v);                                            // 0x174080
void* value_alloc(s32 n);                                                  // 0x17419c
char* value_text(u32 type, const void* v);                                 // 0x17480c
f32 value_float(u32 type, const void* v);                                  // 0x173cec
s32 value_int(u32 type, const void* v);                                     // 0x174f74
s32 get_variable(FlashSprite* s, const char* name, u32* type, const void** val);   // 0x175294
s32 set_variable(FlashSprite* s, const char* name, u32 type, const void* v);       // 0x1756b0
FlashSprite* sprite_of(FlashObj* o);                                       // 0x17745c

struct FlashFont {
    be<u32> count;                 // 0x00
    u8 _04[2];
    be<u16> height;                // 0x06
    u8 _08[4];
    be<u16> flags;                 // 0x0c
    u8 _0e[2];
    bep<const u8> shapes_big;      // 0x10
    bep<const u8> shapes_small;    // 0x14
    bep<const be<u16>> advances;   // 0x18
    bep<const be<u16>> codes;      // 0x1c
    be<f32> big_min;               // 0x20
};
GOWC_SIZE(FlashFont, 0x24);

struct FlashEditDef {
    be<u16> var;                   // 0x00
    be<u16> text;                  // 0x02
    be<u16> font;                  // 0x04
    be<u16> height;                // 0x06
    be<u32> color;                 // 0x08
    be<u16> max_len;               // 0x0c
    be<u16> x0;                    // 0x0e
    u8 _10[2];
    be<u16> x1;                    // 0x12
    u8 _14[2];
    be<u16> x2;                    // 0x16
    u8 _18[2];
    be<u16> width;                 // 0x1a
    u8 _1c[2];
    u8 align;                      // 0x1e
    u8 _1f;
};
GOWC_SIZE(FlashEditDef, 0x20);

struct FlashGlyph {
    be<u32> what;                  // 0x00
    be<s16> x;                     // 0x04
    be<s16> style;                 // 0x06
};
GOWC_SIZE(FlashGlyph, 0x08);

struct FlashEdit : FlashObj {
    be<u32> type;                  // 0x08
    be<u32> value;                 // 0x0c
    be<u32> shown;                 // 0x10
    bep<FlashPlayer> player;       // 0x14
    be<s32> glyphs;                // 0x18
    be<s32> sprites;               // 0x1c
    bep<FlashGlyph> items;         // 0x20
};
GOWC_SIZE(FlashEdit, 0x24);

struct FlashText : FlashObj {
    bep<FlashPlayer> player;       // 0x08
};

struct FlashTypeOn {
    bep<const char> first;         // 0x00
    bep<const char> last;          // 0x04
    be<u32> active;                // 0x08
    be<u32> at_first;              // 0x0c
    be<u32> done;                  // 0x10
    be<s32> shown;                 // 0x14
    be<f32> time;                  // 0x18
};
GOWC_SIZE(FlashTypeOn, 0x1c);
extern FlashTypeOn g_flash_type_on;   // 0x69e7c8

struct FlashMsgStyle {
    be<f32> rate;                  // 0x00
    u8 style1_rg[2];               // 0x04
    u8 style2_gb[2];               // 0x06
    be<f32> slant[2];              // 0x08
};
GOWC_SIZE(FlashMsgStyle, 0x10);
extern FlashMsgStyle g_flash_msg_style;   // 0x52b288

void flash_type_on_start(const char* first, const char* last);            // 0x177278
void flash_type_on_stop();                                                  // 0x1772a4
u32 flash_type_on_finish();                                                 // 0x1772d0

void place_matrix(Mat4* out, const u8* rec, const Mat4* m);               // 0x17709c

void flash_shape_draw(const u8* shape, FlashPlayer* p, u32 depth, const Mat4* m, const be<u16>* cx, u32 flag);   // 0x1781a4
void flash_text_update(const u8* text, FlashObj* o, u32 depth, const Mat4* m, const be<u16>* cx);              // 0x178968
void flash_edit_update(const FlashEditDef* def, FlashEdit* o, u32 depth, const Mat4* m, const be<u16>* cx);    // 0x1796f8
void flash_edit_clear(FlashEdit* o);                                       // 0x177764
void flash_edit_release(FlashEdit* o);

void flash_inst_update(ObjClass* c, ObjHdr* o);                            // 0x182518
void flash_inst_advance(FlashInst* f);                                     // 0x182188
FlashSprite* flash_sprite_new(FlashObj* parent, const char* name, const FlashSpriteDef* def, FlashPlayer* p);
void flash_sprite_update(const FlashSpriteDef* def, FlashSprite* s, u32 depth, const Mat4* m, const be<u16>* cx);   // 0x179130

}
