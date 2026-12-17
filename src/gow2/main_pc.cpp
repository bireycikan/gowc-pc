#include "gow2/boot/boot.h"
#include "gowc/arena.h"
#include "platform/game_copy.h"
#include "platform/harness/harness.h"
#include "sdk/libc.h"

namespace gowc::boot { int game_main2(int argc, char** argv); }


int main(int, char**) {
    gowc::arena::init();
    gowc::harness::register_game_commands();
    gowc::harness::start(2);   // PC: TCP control server when GOWC_HARNESS is set
    if (!gowc::game_copy::ensure()) return 0;
    gowc::sdk::libc_init();
    gowc::boot::run_static_initializers();
    static char arg0[] = "/dev_bdvd/PS3_GAME/USRDIR/GOW2.self";
    static char* argv[] = {arg0, nullptr};
    return gowc::boot::game_main2(1, argv);
}
