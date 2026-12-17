#pragma once
#include "gow1/engine/collision.h"
#include "gow1/engine/object.h"

namespace gowc::engine {

struct CollisionObj2 : Obj {
    be<u32> _20[3];          // 0x20
    be<u32> _2c;             // 0x2c
    be<u32> _30[4];          // 0x30
    be<u32> _40;             // 0x40
    bep<CollShape> shape;    // 0x44
    be<u32> group;           // 0x48
};
GOWC_SIZE(CollisionObj2, 0x4c);

struct CollShapeVt2 {
    void (*slot[15])();
};

struct CollShape2 {
    bep<const CollShapeVt2> vt;   // 0x00
    bep<CollisionObj2> owner;     // 0x04
};

}
