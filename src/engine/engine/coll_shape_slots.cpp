#include "gow1/engine/collision.h"

namespace gowc::engine {

// @gow1 00388edc @gow1 00388ee0 @gow2 00421618 @gow2 0042161c
void shape_view_pass(CollShape*, u32) {}
// @gow1 00388ee4 @gow2 0042160c
void shape_view_at(CollShape*, Vec4, u32) {}

// @gow1 00388ef0 @gow2 00421620
u32 collision_mesh_kind(CollShape* s) { return static_cast<CollisionMesh*>(s)->kind; }

// @gow1 00388ef8 @gow2 00421628
u32 collision_mesh_joint(CollShape* s) { return static_cast<CollisionMesh*>(s)->joint_index; }

// @gow1 00388eb8 @gow1 00388ebc @gow1 00388ec0 @gow2 004215f4 @gow1 00388ecc @gow1 00388ed0 @gow2 00421600
// @gow1 00388ed4
void shape_nop(CollShape*) {}
// @gow1 00388ec4 @gow2 004215f8 @gow2 00421604
u32 shape_zero(CollShape*) { return 0; }

// @gow1 00166798 @gow2 0025c4c8
s32 collision_mesh_hit_sphere2(CollShape*, Vec4, Vec4) { return 0; }

}
