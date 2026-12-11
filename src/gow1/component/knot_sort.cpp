#include "gow1/component/knot_sort.h"

#include "gow1/render/dinkum_sort.h"
#include "sdk/libc/ps3std/exception.h"

namespace gowc::component {

namespace {

struct Knot {
    be<f32> t;
    be<f32> rest[5];
};
static_assert(sizeof(Knot) == 0x18);

struct TimeLess {
    bool operator()(const Knot& a, const Knot& b) const { return f32(a.t) < f32(b.t); }
};

struct KnotOps : render::dinkum::SortOps<KnotOps, Knot, TimeLess> {
    static render::dinkum::SortRange<Knot> partition(Knot* first, Knot* last);
    static void sort(Knot* first, Knot* last, s32 ideal);
};

// @gow1 00438728 @gow2 00401f08
render::dinkum::SortRange<Knot> KnotOps::partition(Knot* first, Knot* last) {
    return render::dinkum::unguarded_partition<KnotOps>(first, last);
}

// @gow1 00439898 @gow2 00403078
void KnotOps::sort(Knot* first, Knot* last, s32 ideal) { render::dinkum::sort<KnotOps>(first, last, ideal); }

}

void knot_sort(void* first, void* last, s32 ideal) {
    KnotOps::sort(static_cast<Knot*>(first), static_cast<Knot*>(last), ideal);
}

// @gow1 0043a430 @gow2 00403c10
[[noreturn]] void knot_vec_xlen(void*) { ps3std::throw_length_error("vector<T> too long"); }

}
