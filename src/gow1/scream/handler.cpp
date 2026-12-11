#include "gow1/scream/handler.h"
#include "gow1/scream/grain.h"
#include "gow1/scream/play.h"
#include "gow1/scream/voice.h"

#include <cstdio>
#include <cstring>

#include "gow1/scream/sound_api.h"
#include "sdk/ps3_api.h"

namespace gowc::snd {

fnp<void(const char*)> g_print_func = print_default;   // @gow1 00532608 @gow2 0056d8b8

namespace {

u32 group_bit(s8 group) {
    u32 n = u32(s32(group)) & 0x3f;
    return n < 32 ? 1u << n : 0;
}

[[noreturn]] void hang_forever() {
    for (volatile int spin = 1; spin;) {
    }
    for (;;) {
    }
}

u32 name_word(const SoundName* e) {
    u32 w;
    std::memcpy(&w, e->name, 4);
    return w;
}

}

// @gow1 003db4d8 @gow2 004457a8
void set_print_func(void (*func)(const char*)) {
    if (func) {
        g_print_func = func;
        return;
    }
    g_print_func = print_default;
}

// @gow1 003db500 @gow2 004457d0
void set_grain_debug(s32 on) { g_grain_debug = on; }

// @gow1 003db510 @gow2 004457e0
s32 get_grain_debug() { return g_grain_debug; }

// @gow1 003db520 @gow2 004457f0
void vprint(const char* fmt, va_list ap) {
    std::vsnprintf(g_print_buffer, 0x200, fmt, ap);
    g_print_func(g_print_buffer);
}

// @gow1 003db588 @gow2 00445858
void debug_print(const char* fmt, ...) {
    if (g_grain_debug != 0) {
        va_list ap;
        va_start(ap, fmt);
        vprint(fmt, ap);
        va_end(ap);
    }
}

// @gow1 003db5e8 @gow2 004458b8
void print(const char* fmt, ...) {
    if (g_quiet == 0) {
        va_list ap;
        va_start(ap, fmt);
        vprint(fmt, ap);
        va_end(ap);
    }
}

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wformat-security"
#endif
// @gow1 003db648 @gow2 00445918
void print_default(const char* text) {
    std::printf(text);
}
#if defined(__clang__)
#pragma clang diagnostic pop
#endif

// @gow1 003db670 @gow2 00445940
void init_handler_pool(Handler* pool, s32 count, u32 kind, s32 stride) {
    if (count < 1) return;
    u8* p = reinterpret_cast<u8*>(pool);
    for (s32 i = 0; i < count; i++, p += stride) {
        Handler* h = reinterpret_cast<Handler*>(p);
        h->handle = u32(i) << 16 | kind << 24 | 1;
        h->voices.bits[5] = 0;
        h->data = 0;
        h->effects = nullptr;
        h->flags = 0;
        h->vol_group = 0;
        for (int w = 0; w < 5; w++) h->voices.bits[w] = 0;
    }
}

// @gow1 003db6e0 @gow2 004459b0
s32 next_voice(const Handler* h, s32 from) {
    for (s32 v = from; v <= 0xbf; v++) {
        s32 word = v / 32;
        s32 bit = v - word * 32;
        u32 mask = bit >= 0 ? 1u << bit : 0;
        if (mask & h->voices.bits[word]) return v;
    }
    return -1;
}

// @gow1 003db760 @gow2 00445a30
s32 run_effects(Effect* e, Handler* h) {
    if (e->next && run_effects(e->next, h) == 1) return 1;
    if (s32(e->flags) < 0) return 0;
    s32 left;
    if (e->_08 == 1) {
        left = e->_04 - 1;
        e->_04 = left;
    } else {
        left = e->_04;
    }
    if (left != 0) return 0;
    return e->callback(e, h);
}

// @gow1 003db848 @gow2 00445b18
void free_effects(Effect* e) {
    if (e->next) free_effects(e->next);
    e->flags = 0;
}

// @gow1 003db890 @gow2 00445b60
Effect* find_effect(Handler* h, u32 mask) {
    for (Effect* e = h->effects; e; e = e->next) {
        if (mask & e->flags) return e;
    }
    return nullptr;
}

// @gow1 003db8c8 @gow2 00445b98
Effect* alloc_effect() {
    for (int i = 0; i < 64; i++) {
        if (!(g_effects[i].flags & 1)) {
            g_effects[i].flags = 1;
            g_effects[i].next = nullptr;
            return &g_effects[i];
        }
    }
    return nullptr;
}

// @gow1 003db938 @gow2 00445c08
void add_effect(Handler* h, Effect* e) {
    if (!h->effects) {
        h->effects = e;
        return;
    }
    Effect* last = h->effects;
    while (last->next) last = last->next;
    last->next = e;
}

// @gow1 003db968 @gow2 00445c38
void init_handler_types() {
    for (int i = 0; i < 8; i++) {
        HandlerType* t = g_handler_types[i];
        if (t && t->init) t->init();
    }
}

// @gow1 003db9e8 @gow2 00445cb8
void init_handler_system() {
    init_handler_pool(g_sound_handlers, 0x100, kHandlerBlock, sizeof(SoundHandler));
    init_handler_types();
    for (Effect& e : g_effects) {
        e.next = nullptr;
        e.flags = 0;
    }
    g_active_head = nullptr;
    g_active_tail = nullptr;
}

// @gow1 003dba50 @gow2 00445d20
PlayFunc* find_play_func(u32 type_id) {
    for (int i = 0; i < 8; i++) {
        HandlerType* t = g_handler_types[i];
        if (t && t->id == type_id) return t->play.get();
    }
    return nullptr;
}

// @gow1 003dbaa0 @gow2 00445d70
HandlerType* find_handler_type(u32 type_id) {
    for (int i = 0; i < 8; i++) {
        HandlerType* t = g_handler_types[i];
        if (t && t->id == type_id) return t;
    }
    return nullptr;
}

// @gow1 003dbae0 @gow2 00445db0
HandlerType* get_handler_type(s32 kind) {
    if (kind > 7) return nullptr;
    return g_handler_types[kind];
}

// @gow1 003dbb08 @gow2 00445dd8
f32 stream_group_gain(s32 group) {
    if (group > 0x1e) return 1.0f;
    f32 atten = f32(s32(g_group_atten[group])) * (1.0f / 65536.0f);
    if (u16(s16(g_volume_curve)) != 2) {
        f32 v = f32(s32(g_group_volume[group]));
        return atten * atten * (v * v * (1.0f / 1024.0f)) * (1.0f / 1024.0f);
    }
    return atten * f32(s32(g_group_volume[group])) * (1.0f / 1024.0f);
}

// @gow1 003dbbc0 @gow2 00445e90
void update_streams() {
    Handler* h = g_active_head;
    s32 phase = s32(u32(get_tick()) % 3);
    s32 mode = phase == 0 ? 0x1046 : 0x1047;
    u8 info[0x38];
    for (; h; h = h->next_active) {
        if (handle_kind(h->handle) != kHandlerVagStream) continue;
        if (h->flags & 2) continue;
        HandlerType* t = g_handler_types[kHandlerVagStream];
        if (!t || !t->update) continue;
        if (!g_812618(h->handle)) continue;
        g_81261c(h->handle, mode);
        g_812620(h->handle, info);
    }
}

// @gow1 003dbd48 @gow2 00446018
void dump_handle_info(Handler* h) {
    auto* s = static_cast<SoundHandler*>(h);
    print("Sound Handle Info (Tick = %d):\n", get_tick());
    print("   Handle: %x\n", u32(h->handle));
    print("     Type: %s\n", g_handler_type_names[handle_kind(h->handle)]);
    print("    Index: %d\n", handle_slot(h->handle));
    print("   Volume: %d\n", s32(s16(s->vol_base)));
    if (handle_kind(h->handle) != kHandlerBlock) return;
    print("        BlockPtr = 0x%8.8x\n", u32(s->block.addr));
    if (s->block->flags & 0x100) print("      Block Name = %s\n", s->block->names->name);
    u32 id = s->block->bank_id;
    print("         BlockID = %c%c%c%c\n", id >> 24, id >> 16 & 0xff, id >> 8 & 0xff, id & 0xff);
    print("           Sound = 0x%8.8x\n", u32(h->data));
    print("     Sound Index = %d\n", (u32(s->sfx.addr) - u32(s->block->sounds.addr)) / 12);
    print("\t  Next Grain = %d\n", s32(s16(s->next_grain)));
    print("      start tick = %d\n", s32(s->start_tick));
}

// @gow1 003dbed0 @gow2 004461a0
void print_handler(Handler* h, u32 what) {
    u32 handle = h->handle;
    u32 kind = handle_kind(handle);
    if (kind == kHandlerBlock) {
        if (!(what & 1)) return;
        auto* s = static_cast<SoundHandler*>(h);
        u32 index = (u32(s->sfx.addr) - u32(s->block->sounds.addr)) / 12;
        char bank[0x80] = {};
        char sound[0x80] = {};
        if (s->block->flags & 0x100) {
            BlockNames* names = s->block->names;
            SoundName* e = names->sounds;
            std::strcpy(bank, names->name);
            s32 empty_left = 32;
            for (;; e++) {
                if (name_word(e) == 0) {
                    if (--empty_left == 0) break;
                } else if (s16(e->index) == s32(index)) {
                    std::strcpy(sound, e->name);
                    break;
                }
            }
        }
        f32 gain = stream_group_gain(s->vol_group);
        f32 vol = f32(s32(s16(h->sound_vol)) + s32(s16(s->vol_mod))) / 127.0f * (f32(s32(s16(h->vol))) * gain);
        print("handle %x (sound %d: %s, bank=%s), starttick=%d, gamevol=%d, actualvol=%.0f, gamepan=%d, "
              "actualpan=%d, regs=%d, %d, %d, %d\n",
              handle, index, sound, bank, s32(s->start_tick), s32(s16(s->vol_base)), f64(vol),
              s32(s16(s->pan_base)), s32(s16(h->pan)), s32(s->regs[0]), s32(s->regs[1]), s32(s->regs[2]),
              s32(s->regs[3]));
    } else if (kind == kHandlerVagStream) {
        if (!(what & 2)) return;
        s32 group = h->vol_group;
        f32 gain = stream_group_gain(group);
        f32 vol = f32(s32(s16(h->vol))) * gain;
        print("handle %x (stream), groupvol=%d, actualvol=%.0f, actualpan=%d\n", handle,
              s32(g_group_volume[group]), f64(vol), s32(s16(h->pan)));
    }
}

// @gow1 003dc1d0 @gow2 004464a0
void print_active_handlers(u32 what) {
    Handler* h = g_active_head;
    print("---------------------- ACTIVE SCREAM SOUNDS ----------------------\n");
    s32 count = 0;
    for (; h; h = h->next_active) {
        count++;
        print_handler(h, what);
    }
    print("..... tick %d had %d sounds playing .....................................\n", get_tick(), count);
}

// @gow1 003dc268 @gow2 00446538
void unregister_handler_type(HandlerType* t) {
    tick_lock();
    for (s32 i = 0; i < s32(t->num_kinds); i++) {
        u32 kind = t->kinds[i];
        if (g_handler_types[kind]) g_handler_types[kind] = nullptr;
    }
    tick_unlock();
}

// @gow1 003dc2f8 @gow2 004465c8
void register_handler_type(HandlerType* t) {
    tick_lock();
    for (s32 i = 0; i < s32(t->num_kinds); i++) {
        u32 kind = t->kinds[i];
        if (g_handler_types[kind]) {
            print("SCREAM: Error registering type!\n");
            hang_forever();
        }
        g_handler_types[kind] = t;
    }
    tick_unlock();
}

// @gow1 003dc3c0 @gow2 00446690
void remove_effect(Handler* h, Effect* e) {
    if (!e) return;
    tick_lock();
    Effect* p = h->effects;
    e->flags &= ~1u;
    if (e == p) {
        h->effects = e->next;
    } else {
        for (; p; p = p->next) {
            if (p->next == e) {
                p->next = e->next;
                break;
            }
        }
    }
    tick_unlock();
}

// @gow1 003dc470 @gow2 00446740
void remove_effect_by_mask(Handler* h, u32 mask) {
    if (Effect* e = find_effect(h, mask)) remove_effect(h, e);
}

// @gow1 003dc4c8 @gow2 00446798
void activate_handler(Handler* h) {
    tick_lock();
    h->next_active = nullptr;
    h->handle |= kHandleActive;
    h->prev_active = nullptr;
    Handler* tail = g_active_tail;
    if (!tail) {
        g_active_tail = h;
        g_active_head = h;
        tick_unlock();
        return;
    }
    if (h != tail) {
        h->prev_active = tail;
        tail->next_active = h;
        g_active_tail = h;
        tick_unlock();
        return;
    }
    tick_unlock();
    print("SCREAM: Crap... active sound list problem!\n");
    hang_forever();
}

namespace {

Handler* claim_handler(Handler* h, s32 slot, u32 kind, u32 data) {
    u32 serial = u16(u16(h->handle) + 1);
    h->flags = 0;
    h->data = data;
    h->next_active = nullptr;
    h->prev_active = nullptr;
    h->parent = nullptr;
    h->first_child = nullptr;
    h->next_sibling = nullptr;
    h->handle = serial | u32(slot) << 16 | kind << 24;
    return h;
}

}

// @gow1 003dc580 @gow2 00446850
Handler* alloc_handler_in(void* pool, s32 first, s32 end, u32 kind, s32 stride, u32 data) {
    tick_lock();
    if (first < end) {
        for (s32 slot = first; slot < end; slot++) {
            auto* h = reinterpret_cast<Handler*>(static_cast<u8*>(pool) + slot * stride);
            if (h->data == 0) {
                claim_handler(h, slot, kind, data);
                tick_unlock();
                return h;
            }
        }
    }
    tick_unlock();
    return nullptr;
}

// @gow1 003dc6e0 @gow2 004469b0
Handler* alloc_handler(void* pool, s32 count, u32 kind, s32 stride, u32 data) {
    tick_lock();
    for (s32 slot = 0; slot < count; slot++) {
        auto* h = reinterpret_cast<Handler*>(static_cast<u8*>(pool) + slot * stride);
        if (h->data == 0) {
            claim_handler(h, slot, kind, data);
            tick_unlock();
            return h;
        }
    }
    tick_unlock();
    return nullptr;
}

// @gow1 003dc820 @gow2 00446af0
void stop_groups(u32 group_mask) {
    Handler* h = g_active_head;
    tick_lock();
    for (; h; h = h->next_active) {
        if ((group_bit(h->vol_group) & group_mask) && s32(h->handle) < 0) stop_sound(h->handle);
    }
    tick_unlock();
}

// @gow1 003dc8c0 @gow2 00446b90
void continue_handler(Handler* h, s32 children) {
    u32 kind = handle_kind(h->handle);
    if (children) {
        for (Handler* c = h->first_child; c; c = c->next_sibling) continue_handler(c, 1);
    }
    resume_handler_voices(h);
    h->flags &= ~2;
    if (kind <= 7) {
        HandlerType* t = g_handler_types[kind];
        if (t && t->pause) t->pause(h, 0);
    }
}

// @gow1 003dc9b0 @gow2 00446c80
void continue_groups(u32 group_mask) {
    Handler* h = g_active_head;
    tick_lock();
    for (; h; h = h->next_active) {
        if ((group_bit(h->vol_group) & group_mask) && (h->flags & 2)) continue_handler(h, 1);
    }
    tick_unlock();
}

// @gow1 003dca68 @gow2 00446d38
void pause_handler(Handler* h, s32 children) {
    u32 kind = handle_kind(h->handle);
    if (children) {
        for (Handler* c = h->first_child; c; c = c->next_sibling) pause_handler(c, 1);
    }
    h->flags |= 2;
    pause_handler_voices(h);
    if (kind <= 7) {
        HandlerType* t = g_handler_types[kind];
        if (t && t->pause) t->pause(h, 1);
    }
}

// @gow1 003dcb50 @gow2 00446e20
void pause_groups(u32 group_mask) {
    Handler* h = g_active_head;
    tick_lock();
    for (; h; h = h->next_active) {
        if ((group_bit(h->vol_group) & group_mask) && !(h->flags & 2)) pause_handler(h, 1);
    }
    tick_unlock();
}

// @gow1 003dcc08 @gow2 00446ed8
Handler* get_handler(u32 handle) {
    if (handle == 0) return nullptr;
    if (handle == 0xffffffffu) {
        report_error(0x64, 0, 0, 0, 0);
        return nullptr;
    }
    u32 kind = handle_kind(handle);
    s32 slot = s32(handle_slot(handle));
    if (kind == kHandlerBlock) {
        if (slot > 0xff) {
            report_error(0x65, handle, 0, 0, 0);
            return nullptr;
        }
        if (g_sound_handlers[slot].handle == handle) return &g_sound_handlers[slot];
    } else if (kind > 7) {
        return nullptr;
    }
    HandlerType* t = g_handler_types[kind];
    if (!t || !t->lookup) return nullptr;
    return t->lookup(handle);
}

// @gow1 003dcd28 @gow2 00446ff8
void attach_child(Handler* parent, u32 child_handle) {
    tick_lock();
    Handler* c = get_handler(child_handle);
    if (c) {
        if (c == parent || c->parent) {
            report_error(0x75, 0, 0, 0, 0);
            tick_unlock();
            return;
        }
        Handler* first = parent->first_child;
        c->parent = parent;
        if (!first) {
            parent->first_child = c;
        } else {
            Handler* last = first;
            while (last->next_sibling) last = last->next_sibling;
            last->next_sibling = c;
        }
    }
    tick_unlock();
}

// @gow1 003dce00 @gow2 004470d0
void free_handler(Handler* h, s32 children) {
    if (!children && !h->parent && h->first_child) {
        report_error(0x78, 0, 0, 0, 0);
        children = 1;
    }
    tick_lock();
    if (children) {
        while (h->first_child) free_handler(h->first_child, children);
    }
    if (h->effects) {
        free_effects(h->effects);
        h->effects = nullptr;
    }
    Handler* prev = h->prev_active;
    if (!prev) {
        g_active_head = h->next_active;
    } else if (prev->next_active == h) {
        prev->next_active = h->next_active;
    } else {
        print("list problem 1!\n");
        dump_handle_info(h);
    }
    Handler* next = h->next_active;
    if (!next) {
        g_active_tail = h->prev_active;
    } else if (next->prev_active == h) {
        next->prev_active = h->prev_active;
    } else {
        print("list problem 2!\n");
        dump_handle_info(h);
    }
    if (Handler* parent = h->parent) {
        Handler* first = parent->first_child;
        if (h == first) {
            parent->first_child = h->next_sibling;
        } else {
            Handler* p = first;
            for (;;) {
                if (!p) {
                    tick_unlock();
                    report_error(0x74, 0, 0, 0, 0);
                    return;
                }
                if (p->next_sibling == h) break;
                p = p->next_sibling;
            }
            p->next_sibling = h->next_sibling;
        }
        Handler* kids = h->first_child;
        for (Handler* c = kids; c; c = c->next_sibling) c->parent = h->parent;
        parent = h->parent;
        if (!parent->first_child) {
            parent->first_child = kids;
        } else {
            Handler* last = parent->first_child;
            while (last->next_sibling) last = last->next_sibling;
            last->next_sibling = kids;
        }
    }
    h->data = 0;
    h->handle &= ~kHandleActive;
    tick_unlock();
}

// @gow1 003dd0a0 @gow2 00447370
void stop_handler(Handler* h, s32 children, s32 immediate, s32 c) {
    if (c != 0 && immediate == 0 && (h->flags & 4)) return;
    tick_lock();
    if (s32(h->handle) >= 0) {
        tick_unlock();
        return;
    }
    bool again = false;
    u8 flags = h->flags;
    h->flags = flags | 4;
    if (flags & 4) {
        again = true;
        immediate = 1;
        children = 1;
    }
    if (children && h->first_child) {
        for (Handler* ch = h->first_child; ch; ch = ch->next_sibling) stop_handler(ch, children, immediate, c);
        if (s32(h->handle) >= 0) {
            tick_unlock();
            return;
        }
    }
    u32 kind = handle_kind(h->handle);
    if (kind == kHandlerAme) {
        u8* state = ptr<u8>(*ptr<be<u32>>(u32(h->data) + 0x18) + 6);
        *state &= ~2;
    } else if (kind == kHandlerBlock) {
        auto* s = static_cast<SoundHandler*>(h);
        if (again) {
            stop_sound_script(s, 1, c);
        } else if (stop_sound_script(s, immediate, c) != 0) {
            tick_unlock();
            return;
        }
    } else {
        HandlerType* t = g_handler_types[kind];
        if (t && t->stop) t->stop(h, immediate);
        tick_unlock();
        return;
    }
    tick_lock();
    if (immediate != 0 || (h->flags & 2)) {
        kill_voices(&h->voices, 1);
    } else {
        key_off_voices(&h->voices, 1);
    }
    tick_unlock();
    if (s32(h->handle) < 0) free_handler(h, 0);
    tick_unlock();
}

// @gow1 003dd328 @gow2 004475f8
void update_handlers() {
    for (Handler* h = g_active_head; h; h = h->next_active) {
        u32 kind = handle_kind(h->handle);
        if (kind == kHandlerBlock) {
            if (!(h->flags & 2) && sound_run_grains(static_cast<SoundHandler*>(h)) != 0) {
                stop_handler(h, 1, 0, 0);
                continue;
            }
        } else if (kind <= 7) {
            HandlerType* t = g_handler_types[kind];
            if (t && t->update && t->update(h) != 0) {
                stop_handler(h, 1, 0, 0);
                continue;
            }
        }
        if (h->effects && !(h->flags & 2) && run_effects(h->effects, h) != 0) stop_handler(h, 1, 0, 0);
    }
    if (g_8126a4 != 0 && g_8126a8 > 0) g_8126a8 -= 1;
}

// @gow1 003dd480 @gow2 00447750
s32 stop_child_with_data(Handler* parent, u32 data) {
    Handler* first = parent->first_child;
    Handler* c = first;
    for (; c; c = c->next_sibling) {
        if (u32(c->data) == data) break;
    }
    if (!c) return 0;
    if (first == c) {
        parent->first_child = c->next_sibling;
    } else {
        for (Handler* p = first; p;) {
            Handler* n = p->next_sibling;
            if (n == c) {
                p->next_sibling = c->next_sibling;
                break;
            }
            p = n;
        }
    }
    c->parent = nullptr;
    stop_handler(c, 1, 0, 0);
    return 1;
}

// @gow1 003dd548 @gow2 00447818
void stop_all_handlers() {
    Handler* h = g_active_head;
    tick_lock();
    for (; h; h = h->next_active) {
        if (s32(h->handle) >= 0) print("testing deactivated handler on the active list!\n");
        if (!h->parent && !(h->flags & 4)) stop_handler(h, 1, 1, 0);
    }
    VoiceFlags all;
    for (auto& w : all.bits) w = 0xffffffffu;
    kill_voices(&all, 1);
    tick_unlock();
    while (g_active_head) sys_timer_usleep(33000);
}

// @gow1 003dd658 @gow2 00447928
void stop_handle(u32 handle, s32 children, s32 immediate, s32 c) {
    if (Handler* h = get_handler(handle)) stop_handler(h, children, immediate, c);
}

// @gow1 003dd6d8 @gow2 004479a8
void stop_sounds_of(u32 data, s32 immediate, s32 c) {
    for (Handler* h = g_active_head; h; h = h->next_active) {
        if (u32(h->data) == data) stop_handle(h->handle, 1, immediate, c);
    }
}

// @gow1 003dd768 @gow2 00447a38
s32 get_tick() { return g_tick; }

// @gow1 003dd778 @gow2 00447a48
void set_tick(s32 tick) { g_tick = tick; }

}
