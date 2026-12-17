#include "gowc/types.h"
#include <cstring>
#include "gow1/savedata/save_data.h"

extern "C" {
extern gowc::u8 g_00577ea8[0x7c8];
extern gowc::u8 g_00543718[0x18];
extern gowc::be<gowc::u32> g_005761f4;
extern gowc::be<gowc::u32> g_00577e48;
extern gowc::be<gowc::f32> g_0056baec;
extern gowc::u8 g_00577c30[0x278];
extern gowc::be<gowc::u32> g_00581910;
extern gowc::be<gowc::u32> g_0058b920;
extern gowc::be<gowc::u16> g_005434a0;
extern gowc::be<gowc::u32> g_0057678c;
}

namespace gowc::game {
s32 save_auto_load_step2();                                     // 0xbb64c
s32 save_check_slots2();                                        // 0xbb418
void save_slot_describe2(s32 slot);                             // 0xbaea8
void game_memory_card_images_set2(u8* g, const be<s32>* ids);   // 0x38318
void save_manager_2b8_clear2();                                 // 0xbacb8
void save_data_checksum_set2();                                 // 0xbac24
void game_prompts_redraw2(u32 g);                               // 0x31bc0

namespace {
constexpr u32 kSlotMagic = 0xcafebad4u;
u8* mgr() { return g_00577ea8; }
be<u32>& mw(u32 off) { return *reinterpret_cast<be<u32>*>(g_00577ea8 + off); }
be<f32>& wait() { return *reinterpret_cast<be<f32>*>(g_00577ea8 + 0x7c4); }
be<s32>& answer() { return *reinterpret_cast<be<s32>*>(g_00543718); }
be<s32>& step() { return *reinterpret_cast<be<s32>*>(g_00543718 + 0xc); }
be<s32>& slot() { return *reinterpret_cast<be<s32>*>(g_00543718 + 0x10); }
u32 game() { return u32(g_005761f4); }
be<u32>& gw(u32 off) { return *ptr<be<u32>>(game() + off); }
void page(u32 p) {
    gw(0x38c) = p;
    game_prompts_redraw2(game());
}
u8* rec(s32 i) { return g_00577ea8 + 0x3c0 + i * 16; }
be<u32>& rw(s32 i, u32 off) { return *reinterpret_cast<be<u32>*>(rec(i) + off); }
void request_clear(s32 s) {
    mw(8) = 0u;
    mw(0x1c) = 0u;
    mw(0xc) = 1u;
    mw(0x20) = 0u;
    mw(0x18) = 0u;
    mw(0x10) = 0u;
    mw(0x24) = 0u;
    mgr()[0x28] = 0;
    mw(0x14) = u32(s);
}
}

// @gow2 000b4794
void level_words_copy2(u8* p) { std::memmove(p, g_00577c30 + 0xb4, 0xa8); }   // @lib gow2 0036b3a4 memmove

// @gow2 000bb49c
s32 save_data_recreate_step2() {
    be<s32>& st = *reinterpret_cast<be<s32>*>(g_00543718 + 8);
    switch (s32(st)) {
    case 0:
        for (s32 i = 0; i < 10; ++i) {
            rw(i, 0) = u32(i);
            rec(i)[0xf] = 0;
            rw(i, 4) = 0u;
            rw(i, 8) = 0u;
            *reinterpret_cast<be<u16>*>(rec(i) + 0xc) = u16(0);
            rec(i)[0xe] = 0;
        }
        mw(0x460) = 0u;
        mw(0x464) = 0u;
        std::memset(mgr() + 0x470, 0, 0x280);   // @lib gow2 00376e44 memset
        std::memset(mgr() + 0x6f0, 0, 0xa8);    // @lib gow2 00376e44 memset
        mw(0x14) = 0xffffffffu;
        mw(8) = 0u;
        mgr()[0x28] = 0;
        mw(0xc) = 1u;
        mw(0x1c) = 0u;
        mw(0x20) = 0u;
        mw(0x18) = 0u;
        mw(0x10) = 0u;
        mw(0x24) = 0u;
        savedata::save_auto_recreate_start(reinterpret_cast<SaveManager*>(mgr()));
        st = s32(st) + 1;
        return 0;
    case 1:
        if (s32(u32(mw(8))) != 2) return 0;
        if (u32(mw(0xc)) != 0) break;
        st = 2;
        return 0;
    case 2:
        mw(0x7c0) = save_check_slots2() != 0 ? 0u : 1u;
        break;
    default:
        return 0;
    }
    st = 0;
    return 1;
}

// @gow2 000bc364
s32 save_screen_step2() {
    const s32 a = s32(answer());
    if (a == -1 && u32(g_00577e48) != 0) {
        step() = -1;
        return -1;
    }
    switch (u32(s32(step()))) {
    case 0:
        step() = 1;
        return 0;
    case 1:
        gw(0x2e8) = 1u;
        if (save_auto_load_step2() == 0) return 0;
        if (u32(mw(0x7c0)) != 0) {
            if (mgr()[0x28] != 0) {
                step() = 0x15;
                return 0;
            }
            const s32 v = s32(u32(mw(0x2c4)));
            const s32 m = (v ^ (v >> 31)) - (v >> 31);
            slot() = -1;
            step() = (((m - 1) >> 31) & 5) + 5;
            return 0;
        }
        if (s32(u32(mw(0xc))) == 1) break;
        step() = s32(u32(mw(0xc))) == 2 ? 0x11 : 0x13;
        return 0;
    case 2:
        save_manager_2b8_clear2();
        answer() = -1;
        page(0x10);
        break;
    case 3:
        if (a == 1) {
            page(0x11);
            step() = s32(step()) + 1;
            save_data_checksum_set2();
            return 0;
        }
        if (a == 0) {
            step() = -1;
            return -1;
        }
        return 0;
    case 4:
        if (save_data_recreate_step2() == 0) return 0;
        if (u32(mw(0x7c0)) == 0) {
            step() = 0xf;
            return 0;
        }
        if (u32(mw(0x2c4)) != 0) break;
        slot() = -1;
        step() = 10;
        return 0;
    case 5: {
        save_manager_2b8_clear2();
        be<s32> pts[10];
        for (s32 i = 0; i < 10; ++i)
            pts[i] = rw(i, 4) == kSlotMagic ? s32(s16(u16(*reinterpret_cast<be<u16>*>(rec(i) + 0xc)))) : -1;
        game_memory_card_images_set2(ptr<u8>(game()), pts);
        slot() = s32(u32(gw(0x2ec))) - 1;
        save_slot_describe2(slot());
        answer() = -1;
        page(0x16);
        break;
    }
    case 6:
        if (a == 0) {
            step() = -1;
            return -1;
        }
        if (a == 1) {
            step() = rw(slot(), 4) == kSlotMagic ? 7 : 9;
            return 0;
        }
        {
            const s32 s = s32(u32(gw(0x2ec))) - 1;
            if (s == s32(slot())) return 0;
            slot() = s;
            save_slot_describe2(s);
        }
        return 0;
    case 7:
        answer() = -1;
        page(0xf);
        break;
    case 8:
        if (a == 1) {
            step() = 9;
            return 0;
        }
        if (a == 0) {
            step() = 5;
            return 0;
        }
        return 0;
    case 9:
        page(0x11);
        save_data_checksum_set2();
        wait() = 2.0f;
        break;
    case 10: {
        if (u32(mw(0x2c4)) == 0) {
            page(0x11);
            wait() = 2.0f;
        }
        request_clear(slot());
        if (s32(slot()) >= 0) {
            const s32 s = slot();
            for (u32 k = 0; k < 4; ++k) mw(0x7c8 + 4 * k) = rw(s, 4 * k);
            rw(s, 0) = u32(s);
            rw(slot(), 4) = kSlotMagic;
            rw(slot(), 8) = u32(g_00581910);
            *reinterpret_cast<be<u16>*>(rec(slot()) + 0xc) = u16(u32(g_0058b920));
            rec(slot())[0xe] = u8(u16(g_005434a0));
            rec(slot())[0xf] = u8(u32(g_0057678c));
        }
        mw(0x460) = u32(mw(0x460)) | u32(mw(0x2b0));
        mw(0x464) = 0u;
        if (u32(gw(0x3b4)) != 0) mw(0x464) = 1u;
        if (u32(gw(0x3b8)) != 0) mw(0x464) = u32(mw(0x464)) | 2u;
        for (u32 i = 0; i < 4; ++i)
            if (!(f32(*reinterpret_cast<be<f32>*>(mgr() + 0x8c + i * 0xa0)) <= 0.0f))
                std::memmove(mgr() + 0x470 + i * 0xa0, mgr() + 0x30 + i * 0xa0, 0xa0);   // @lib gow2 0036b3a4 memmove
        if (s32(u32(mw(0x2c0))) == 5) level_words_copy2(mgr() + 0x6f0);
        break;
    }
    case 0xb:
        savedata::save_auto_save_start(reinterpret_cast<SaveManager*>(mgr()));
        step() = s32(step()) + 1;
        wait() = f32(wait()) - f32(g_0056baec);
        return 0;
    case 0xc:
        if (s32(u32(mw(8))) == 2) step() = u32(mw(0xc)) != 0 ? 0xf : 0xd;
        wait() = f32(wait()) - f32(g_0056baec);
        return 0;
    case 0xd:
        wait() = f32(wait()) - f32(g_0056baec);
        if (!(f32(wait()) <= 0.0f)) return 0;
        save_manager_2b8_clear2();
        answer() = -1;
        page(0x12);
        break;
    case 0xe:
        if (a != 1) return 0;
        page(0x19);
        step() = -1;
        return 1;
    case 0xf:
        wait() = f32(wait()) - f32(g_0056baec);
        if (!(f32(wait()) <= 0.0f)) return 0;
        save_manager_2b8_clear2();
        answer() = -1;
        page(0x13);
        if (s32(slot()) >= 0) {
            const s32 s = slot();
            rw(s, 0xc) = u32(mw(0x7d4));
            rw(s, 0) = u32(mw(0x7c8));
            rw(s, 4) = u32(mw(0x7cc));
            rw(s, 8) = u32(mw(0x7d0));
        }
        break;
    case 0x14:
        if (a == 0) {
            page(0x11);
            step() = 4;
            return 0;
        }
        [[fallthrough]];
    case 0x10:
    case 0x12:
    case 0x16:
        if (a == 1) {
            step() = -1;
            return -1;
        }
        return 0;
    case 0x11:
        save_manager_2b8_clear2();
        answer() = -1;
        page(4);
        break;
    case 0x13:
        wait() = f32(wait()) - f32(g_0056baec);
        if (!(f32(wait()) <= 0.0f)) return 0;
        save_manager_2b8_clear2();
        answer() = -1;
        savedata::save_dialog_retry_load(&answer());
        break;
    case 0x15:
        save_manager_2b8_clear2();
        answer() = -1;
        gw(0x2e8) = 1u;
        savedata::save_dialog_notice_other_user(&answer());
        break;
    default:
        return 0;
    }
    step() = s32(step()) + 1;
    return 0;
}

}
