#include <cstdlib>
#include <cstring>

#include "gowc/arena.h"
#include "platform/render/gcm_state.h"
#include "sdk/ps3_api.h"

using namespace gowc;
using namespace gowc::ps3;

namespace {

enum : u32 {
    CELL_VIDEO_OUT_ERROR_ILLEGAL_CONFIGURATION = 0x8002b221,
    CELL_VIDEO_OUT_ERROR_ILLEGAL_PARAMETER = 0x8002b222,
    CELL_VIDEO_OUT_ERROR_DEVICE_NOT_FOUND = 0x8002b224,
    CELL_VIDEO_OUT_ERROR_UNSUPPORTED_VIDEO_OUT = 0x8002b225,
};
constexpr u32 CELL_VIDEO_OUT_PRIMARY = 0, CELL_VIDEO_OUT_SECONDARY = 1;

struct Mode { u8 id; u16 width, height; };
constexpr Mode kModes[] = {{1, 1920, 1080}, {2, 1280, 720}, {4, 720, 480}, {5, 720, 576},
                           {0xa, 1600, 1080}, {0xb, 1440, 1080}, {0xc, 1280, 1080}, {0xd, 960, 1080}};

u8 output_mode() {
    static const u8 id = [] {
        const char* e = std::getenv("GOWC_VIDEOOUT");
        if (!e) return u8(2);
        int v = std::atoi(e);
        return u8(v == 1080 ? 1 : v == 480 ? 4 : v == 576 ? 5 : 2);
    }();
    return id;
}

CellVideoOutConfiguration g_config{};

}

extern "C" {

// @sdk cellVideoOutGetState
s32 cellVideoOutGetState(u32 videoOut, u32 deviceIndex, CellVideoOutState* state) {
    if (!state) return s32(CELL_VIDEO_OUT_ERROR_ILLEGAL_PARAMETER);
    if (videoOut != CELL_VIDEO_OUT_PRIMARY && videoOut != CELL_VIDEO_OUT_SECONDARY) return s32(CELL_VIDEO_OUT_ERROR_UNSUPPORTED_VIDEO_OUT);
    if (deviceIndex != 0) return s32(CELL_VIDEO_OUT_ERROR_DEVICE_NOT_FOUND);
    std::memset(state, 0, sizeof *state);
    if (videoOut == CELL_VIDEO_OUT_SECONDARY) {
        state->state = 1;
        return 0;
    }
    state->state = 0;
    state->colorSpace = 1;
    state->displayMode.resolutionId = output_mode();
    state->displayMode.scanMode = 1;
    state->displayMode.conversion = 0;
    state->displayMode.aspect = 2;
    state->displayMode.refreshRates = 1;
    return 0;
}

// @sdk cellVideoOutGetResolution
s32 cellVideoOutGetResolution(u32 resolutionId, CellVideoOutResolution* resolution) {
    if (!resolution) return s32(CELL_VIDEO_OUT_ERROR_ILLEGAL_PARAMETER);
    for (const Mode& m : kModes) {
        if (m.id != resolutionId) continue;
        resolution->width = m.width;
        resolution->height = m.height;
        return 0;
    }
    return s32(CELL_VIDEO_OUT_ERROR_ILLEGAL_PARAMETER);
}

// @sdk cellVideoOutConfigure
s32 cellVideoOutConfigure(u32 videoOut, CellVideoOutConfiguration* config, const void* option, u32 waitForEvent) {
    (void)option;
    (void)waitForEvent;
    if (!config) return s32(CELL_VIDEO_OUT_ERROR_ILLEGAL_PARAMETER);
    if (videoOut != CELL_VIDEO_OUT_PRIMARY) return s32(CELL_VIDEO_OUT_ERROR_UNSUPPORTED_VIDEO_OUT);
    bool known = false;
    for (const Mode& m : kModes) known |= m.id == config->resolutionId;
    if (!known) return s32(CELL_VIDEO_OUT_ERROR_ILLEGAL_CONFIGURATION);
    g_config = *config;
    gowc::rsx::g.display_aspect = config->aspect == 1 ? 4.0f / 3.0f : 16.0f / 9.0f;
    gowc::log("[videoout] configured: resolution %u, format %u, aspect %u, pitch %u\n", config->resolutionId, config->format,
              config->aspect, u32(config->pitch));
    return 0;
}

}
