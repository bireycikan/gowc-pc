#include <cstdio>
#include <cstring>

#include "gow1/engine/frame_registry.h"
#include "gow1/engine/level_file.h"
#include "gow1/engine/object.h"

#include "gow1/engine/record_types.h"
#include "shared/engine/sound_bank_load.h"
#include "gow1/mem/heap.h"
#include "gow1/scream/plugin.h"
#include "gow1/sound/sound_init.h"

extern "C" {
extern gowc::u8 g_006cfe0c[0x194];
extern gowc::be<gowc::s32> g_0052b5c0[10];
extern gowc::u8 g_006cffa0[0x10];
}

namespace gowc::engine {

namespace {

struct ListLink {
    bep<ListLink> next;
    bep<ListLink> prev;
};

constexpr u32 sound_header(u32 kind) { return (kind << 16) | 0x18; }

struct SoundBankLoad {
    be<u32> header;          // 0x00
    ListLink link;           // 0x04
    char name[0x18];         // 0x0c
    be<s32> bank;            // 0x24
    be<s32> count;           // 0x28
    bep<SoundEntry> entries; // 0x2c
    bep<u8> owner;           // 0x30
    be<u32> state;           // 0x34
};
GOWC_OFFSET(SoundBankLoad, state, 0x34);
GOWC_SIZE(SoundBankLoad, 0x38);

struct SoundStream {
    be<u32> header;          // 0x00
    ListLink link;           // 0x04
    char name[0x18];         // 0x0c
    be<s32> handle;          // 0x24
};
GOWC_SIZE(SoundStream, 0x28);

ListLink* pending_list() { return reinterpret_cast<ListLink*>(g_006cfe0c + 0x178); }

void list_add_tail(ListLink* list, ListLink* l) {
    ListLink* tail = list->prev;
    l->next = list;
    list->prev = l;
    l->prev = tail;
    tail->next = l;
}

// @gow1 001b3774
void bank_load_started(s32 handle, SoundBankLoad* b) {
    b->bank = handle;
    if (handle != 0) {
        b->state = 2;
        return;
    }
    ListLink* l = &b->link;
    l->prev->next = l->next;
    l->next->prev = l->prev;
    l->next = nullptr;
    l->prev = nullptr;
    list_add_tail(reinterpret_cast<ListLink*>(b->owner.get() + 0x4c), l);
    bank_load_done();
    b->state = 5;
    *reinterpret_cast<be<u32>*>(g_006cfe0c + 0x174) = 0;
}

// @gow1 001b454c @gow1 001b4ab4
void bank_load_construct(SoundBankLoad* b, const char* name, BankFile* f, u8* owner, u32 size) {
    b->header = sound_header(0);
    b->link.next = nullptr;
    b->link.prev = nullptr;
    b->owner = owner;
    b->bank = 0;
    b->count = 0;
    b->entries = nullptr;
    if (std::strncmp(name, "SBK_", 4) == 0) name += 4;
    std::strcpy(b->name, name);
    char reg[0x108];
    std::snprintf(reg, sizeof reg, "SB_%s", name);
    frame_register(current_frame(), reg, addr_of(b));
    const u32 count = u32(f->count);
    b->count = s32(count);
    auto* e = static_cast<SoundEntry*>(mem::alloc(count * sizeof(SoundEntry)));
    for (u32 i = 0; i < count; ++i) {
        e[i].sound = 0;
        e[i].header = sound_header(1);
    }
    b->entries = e;
    b->bank = 0;
    for (s32 i = 0; i < s32(f->count); ++i) {
        SoundEntry* x = &b->entries[i];
        x->sound = 0;
        x->sound = (u32(f->sounds[i].index) & 0x7ff) << 5;
        frame_register(current_frame(), f->sounds[i].name, addr_of(x));
    }
    auto* data = ptr<u8>(addr_of(*reinterpret_cast<bep<void>*>(g_006cfe0c)));
    u8* bank = data + 8 + u32(reinterpret_cast<BankFile*>(data)->count) * sizeof(BankFileSound);
    list_add_tail(pending_list(), &b->link);
    b->state = 1;
    *reinterpret_cast<be<u32>*>(g_006cfe0c + 0x174) = addr_of(bank);
    struct {
        char name[0x14];
        be<u32> data;
        be<u32> size;
    } req;
    std::strncpy(req.name, b->name, sizeof req.name);
    req.data = addr_of(bank);
    req.size = size;
    bank_load_started(snd::plugin_call(0x534d5044, 0xd, 0x1c, addr_of(&req)), b);
}

// @gow1 001b376c
void stream_load_started(s32 handle, SoundStream* s) {
    s->handle = handle;
    bank_load_done();
}

// @gow1 001b575c @gow1 001b49f8
void stream_construct(SoundStream* s, const RecordHeader* rec, const void* data) {
    s->header = sound_header(4);
    s->link.next = nullptr;
    s->link.prev = nullptr;
    std::strcpy(s->name, rec->name);
    s->handle = -1;
    stream_load_started(snd::plugin_call5(0x534d5044, 3, addr_of(s), addr_of(data), rec->size, 0, 0), s);
}

SoundBankLoad* from_link(ListLink* l) {
    return l ? reinterpret_cast<SoundBankLoad*>(reinterpret_cast<u8*>(l) - 4) : nullptr;
}

}

// @gow1 001b47d4
void sound_banks_service() {
    ListLink* head = pending_list();
    SoundBankLoad* b = from_link(head->next);
    while (!b || &b->link != head) {
        SoundBankLoad* next = from_link(b->link.next);
        if (u32(b->state) == 2) {
            const u32 slot = u32(b->bank) & 0xf;
            const u32 flags = *reinterpret_cast<be<u32>*>(sound::g_smpd_shared.state_ptr.get() + 0xf4 + slot * 0x24 + 0x20);
            if (flags & 0x40000) {
                b->state = 3;
                g_0052b5c0[9] = 0;
            }
        } else if (u32(b->state) == 3) {
            bool more = false;
            for (s32 i = 0; s32(g_0052b5c0[9]) < s32(b->count); ++i) {
                SoundEntry* e = &b->entries[s32(g_0052b5c0[9])];
                const s32 h = snd::plugin_call5(0x534d5044, 0x13, u32(s32(b->bank)), (u32(e->sound) >> 5) & 0x7ff,
                                                0, 0, 0);
                entry_set_handle(u32(h), e);
                g_0052b5c0[9] = s32(g_0052b5c0[9]) + 1;
                if (i == 7) {
                    more = true;
                    break;
                }
            }
            if (!more) {
                bank_load_done();
                ListLink* l = &b->link;
                l->prev->next = l->next;
                l->next->prev = l->prev;
                l->next = nullptr;
                l->prev = nullptr;
                auto* list = reinterpret_cast<ListLink*>(b->owner.get() + 0x4c);
                l->next = list;
                ListLink* tail = list->prev;
                list->prev = l;
                l->prev = tail;
                tail->next = l;
                *reinterpret_cast<be<u32>*>(g_006cfe0c + 0x174) = 0;
                b->state = 4;
                g_0052b5c0[9] = -1;
            }
        }
        b = next;
    }
}

// @gow1 001b5818
void* sound_server_load(ObjClass* c, ObjHdr* record, const void* data) {
    auto* rec = reinterpret_cast<RecordHeader*>(record);
    auto* f = const_cast<BankFile*>(static_cast<const BankFile*>(data));
    const u32 kind = (u32(*static_cast<const be<u32>*>(data)) >> 16) & 0xfff;
    if (kind == 4) {
        if (u16(rec->flags) & kRecordOwnBuffer) rec->flags = u16(u16(rec->flags) | kRecordHeld);
        bank_load_begin(f, 0);
        bank_file_swap(f);
        auto* s = static_cast<SoundStream*>(mem::alloc(sizeof(SoundStream)));
        stream_construct(s, rec, data);
        list_add_tail(reinterpret_cast<ListLink*>(reinterpret_cast<u8*>(c) + 0x54), &s->link);
        return s;
    }
    if (kind != 3 && kind != 0) return nullptr;
    if (u16(rec->flags) & kRecordOwnBuffer) rec->flags = u16(u16(rec->flags) | kRecordHeld);
    bank_load_begin(f, 0);
    bank_file_swap(f);
    auto* b = static_cast<SoundBankLoad*>(mem::alloc(sizeof(SoundBankLoad)));
    bank_load_construct(b, rec->name, f, reinterpret_cast<u8*>(c), rec->size);
    return b;
}

// @gow1 001b29ac
s32 sound_volume(s32 which) {
    return s32(*reinterpret_cast<const be<u32>*>(g_006cfe0c + 0x10 + 4 * u32(which)));
}

// @gow1 001b2a04
s32 sound_groups_faded(u32 mask) {
    return s32(mask & u32(*reinterpret_cast<const be<u32>*>(g_006cfe0c + 0x30)));
}

}
