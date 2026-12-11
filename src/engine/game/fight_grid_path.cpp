#include <cmath>
#include <cstdint>
#include <cstring>

#include "engine/game/watched_xform.h"
#include "gow1/foe/fight_grid.h"

namespace gowc::foe {

namespace {
const be<u32>* taken_of(const WatchedXform* w) { return &w->_44; }
bool bit(const be<u32>* m, s32 i) { return (u32(m[i >> 5]) >> (i & 31)) & 1u; }

struct P3 {
    f32 x, y, z;
};
P3 cell_middle(const WatchedXform* w, s32 c) {
    const be<f32>* m = w->m.m;
    const f32 a = f32(c / 11 - 5) * 32.0f;
    const f32 b = f32(c % 11 - 5) * 32.0f;
    P3 p;
    p.x = std::fmaf(b, m[8], std::fmaf(a, m[0], m[12]));
    p.y = std::fmaf(b, m[9], std::fmaf(a, m[1], m[13]));
    p.z = std::fmaf(b, m[10], std::fmaf(a, m[2], m[14]));
    return p;
}
struct GridNode {
    bep<GridNode> parent;   // 0x00
    be<f32> g;              // 0x04
    be<f32> h;              // 0x08
    be<s32> cell;           // 0x0c
};
GOWC_SIZE(GridNode, 0x10);
struct OpenEntry {
    bep<GridNode> node;     // 0x00
    be<f32> f;              // 0x04
};
GOWC_SIZE(OpenEntry, 8);

struct GridPathStatics {
    be<s16> closed_n;               // 0x560a6c
    be<s16> node_n;                 // 0x560a6e
    GridNode nodes[121];            // 0x560a70
    be<s16> path_n;                 // 0x561200
    u8 _pad[2];
    bep<GridNode> path[121];        // 0x561204
    bep<GridNode> closed[121];      // 0x5613e8
};
GOWC_SIZE(GridPathStatics, 0xb60);
GridPathStatics g_grid_path;

OpenEntry* open_at(s32 i) { return reinterpret_cast<OpenEntry*>(game::g_combat_files.entries.get()) + i; }
be<s32>& open_first() { return *reinterpret_cast<be<s32>*>(&game::g_combat_files.capacity); }
be<s32>& open_end() { return *reinterpret_cast<be<s32>*>(&game::g_combat_files.unk_1c); }

void open_push(GridNode* n, f32 f) {
    s32 i = open_first();
    open_first() = i - 1;
    open_at(i - 1)->node = n;
    open_at(i - 1)->f = f;
    while (s32(open_end()) != i && !(f32(open_at(i - 1)->f) <= f32(open_at(i)->f))) {
        const OpenEntry t = *open_at(i);
        *open_at(i) = *open_at(i - 1);
        *open_at(i - 1) = t;
        ++i;
    }
}
}

// @gow1 000d9658 @gow2 000f1960
s32 grid_neighbour(const WatchedXform* w, s32 cell, s32 dir) {
    s32 n;
    switch (dir) {
    case 0:
        if (cell % 11 <= 1) return -1;
        n = cell - 1;
        break;
    case 1:
        if (cell % 11 > 9) return -1;
        n = cell + 1;
        break;
    case 2:
        if (cell <= 10) return -1;
        n = cell - 11;
        break;
    case 3:
        if (cell > 0x6d) return -1;
        n = cell + 11;
        break;
    default:
        return -1;
    }
    if (bit(taken_of(w), n) || bit(w->cells, n)) return -1;
    return n;
}

// @gow1 000da214 @gow2 000f2958
s32 grid_path_next(const WatchedXform* w, s32 from, s32 to) {
    if (to == from) return from;
    GridPathStatics& s = g_grid_path;
    open_first() = s32(open_end());
    s.closed_n = s16(0);
    s.node_n = s16(1);
    GridNode* start = &s.nodes[0];
    start->parent = nullptr;
    start->g = 0.0f;
    const P3 goal = cell_middle(w, to);
    start->cell = from;
    const P3 f0 = cell_middle(w, from);
    const f32 sy = f0.y - goal.y, sx = f0.x - goal.x, sz = f0.z - goal.z;
    const f32 h0 = std::sqrt(std::fmaf(sz, sz, std::fmaf(sx, sx, sy * sy)));
    start->h = h0;
    open_push(start, h0 + 0.0f);
    while (s32(open_end()) != s32(open_first())) {
        const s32 first = open_first();
        GridNode* cur = open_at(first)->node.get();
        open_first() = first + 1;
        if (s32(cur->cell) == to) {
            s.path_n = s16(0);
            for (GridNode* n = cur; n; n = n->parent.get()) {
                const s16 k = s.path_n;
                s.path_n = s16(k + 1);
                s.path[k] = n;
            }
            return s.path[s16(s.path_n) - 2]->cell;
        }
        {
            const s16 k = s.closed_n;
            s.closed_n = s16(k + 1);
            s.closed[k] = cur;
        }
        for (s32 dir = 0; dir <= 3; ++dir) {
            const s32 c = grid_neighbour(w, cur->cell, dir);
            if (c == -1) continue;
            const f32 g = f32(cur->g) + 32.0f;
            GridNode* n = nullptr;
            bool in_open = false, in_closed = false;
            s32 closed_i = -1;
            const s32 count = s32(open_end()) - s32(open_first());
            for (s32 k = 0; k < count; ++k) {
                GridNode* o = open_at(s32(open_first()) + k)->node.get();
                if (s32(o->cell) == c) {
                    n = o;
                    in_open = true;
                    break;
                }
            }
            if (in_open) {
                if (!(f32(n->g) >= g)) continue;
            } else {
                for (s32 k = 0; k < s16(s.closed_n); ++k) {
                    GridNode* o = s.closed[k].get();
                    if (s32(o->cell) == c) {
                        n = o;
                        in_closed = true;
                        closed_i = k;
                        break;
                    }
                }
                if (in_closed) {
                    if (f32(n->g) < g) continue;
                } else {
                    const s16 k = s.node_n;
                    s.node_n = s16(k + 1);
                    n = &s.nodes[k];
                }
            }
            n->parent = cur;
            n->cell = c;
            n->g = g + 0.0f;
            const P3 p = cell_middle(w, c);
            const f32 dy = goal.y - p.y, dx = goal.x - p.x, dz = goal.z - p.z;
            const f32 d2 = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
            n->h = d2 > 0.0f ? std::sqrt(d2) : 0.0f;
            if (in_closed) {
                std::memmove(&s.closed[closed_i], &s.closed[closed_i + 1],
                             u32((s16(s.closed_n) - closed_i) * 4 - 4) & ~3u);   // @lib gow1 0031c5ec memmove
                s.closed_n = s16(s16(s.closed_n) - 1);
            }
            if (in_open) continue;
            open_push(n, f32(n->h) + f32(n->g));
        }
    }
    return from;
}

}
