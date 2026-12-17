#include "gow1/boot/boot.h"
#include "gowc/arena.h"
#include "platform/game_copy.h"
#include "platform/harness/harness.h"
#include "sdk/libc.h"


int main(int, char**) {
    gowc::arena::init();
    gowc::harness::register_game_commands();
    gowc::harness::start(1);   // PC: TCP control server when GOWC_HARNESS is set
    if (!gowc::game_copy::ensure()) return 0;
    gowc::sdk::libc_init();
    gowc::boot::run_static_initializers();
    static char arg0[] = "/dev_bdvd/PS3_GAME/USRDIR/GOW1.self";
    static char* argv[] = {arg0, nullptr};
    return gowc::boot::game_main(1, argv);
}
