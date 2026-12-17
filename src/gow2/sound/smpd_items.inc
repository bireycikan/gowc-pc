// @gow2 002d43c4
s32 smpd_item_named(u32 a, u32 name, u32 handler, u32, u32) {
    s32 i = 0;
    while (u32(g_state.items[i].id) != 0) {
        if (++i == 4) return 0;
    }
    const u32 id = object_assign_id(item_at(i), kKindItem, u32(i));
    ItemSlot& it = g_state.items[i];
    it.vol = s16(ptr<snd::SoundHandler>(handler)->vol_base);
    it.id = id;
    std::strncpy(it.name, ptr<const char>(name), 0x18);
    const s32 n = g_collect_count;
    if (n >= 0) {
        g_collect_count = n + 1;
        collected()[n] = id;
    } else {
        queue_pending(a, id);
    }
    publish_state();
    return 0;
}
