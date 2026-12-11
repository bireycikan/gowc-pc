#include "gow1/boot/boot.h"
#include "gowc/arena.h"
#include "platform/game_copy.h"
#include "sdk/libc/libc.h"

int main(int, char**) {
    gowc::log_stdio();
    gowc::arena::init();
    if (!gowc::game_copy::ensure()) return 0;
    gowc::sdk::libc_init();
    gowc::boot::run_static_initializers();
    static char arg0[] = "/dev_bdvd/PS3_GAME/USRDIR/GOW1.self";
    static char* argv[] = {arg0, nullptr};
    return gowc::boot::game_main(1, argv);
}
