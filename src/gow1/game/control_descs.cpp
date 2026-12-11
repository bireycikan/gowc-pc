#include "gow1/engine/channel_set.h"

namespace gowc::game {

using engine::ChannelButton;
using engine::ChannelDesc;
using engine::ChannelInput;
using engine::ChannelRange;

namespace {

// @gow1 0050512c
ChannelInput k_inputs_free[16] = {
    {16, 3, 0, 90, 1.0f, -1.0f, 0},   {16, 3, 155, 90, 0.0f, -1.0f, 0}, {17, 4, 0, 90, 1.0f, -1.0f, 0},
    {17, 4, 155, 90, 0.0f, -1.0f, 0}, {18, 6, 0, 90, 1.0f, -1.0f, 0},   {18, 6, 155, 90, 0.0f, -1.0f, 0},
    {19, 7, 0, 90, 1.0f, -1.0f, 0},   {19, 7, 155, 90, 0.0f, -1.0f, 0}, {2, 5, 0, 255, 0.0f, -1.0f, 0},
    {0, 5, 0, 255, 0.0f, 1.0f, 0},    {3, 8, 0, 255, 0.0f, -1.0f, 0},   {1, 8, 0, 255, 0.0f, 1.0f, 0},
    {15, 1, 0, 255, 0.0f, -1.0f, 0},  {13, 1, 0, 255, 0.0f, 1.0f, 0},   {12, 2, 0, 255, 0.0f, -1.0f, 0},
    {14, 2, 0, 255, 0.0f, 1.0f, 0},
};
// @gow1 0050522c
ChannelInput k_inputs_viewer[10] = {
    {16, 3, 0, 90, 1.0f, -1.0f, 0},   {16, 3, 155, 90, 0.0f, -1.0f, 0}, {17, 4, 0, 90, 1.0f, -1.0f, 0},
    {17, 4, 155, 90, 0.0f, -1.0f, 0}, {15, 6, 0, 255, 0.0f, -1.0f, 0},  {13, 6, 0, 255, 0.0f, 1.0f, 0},
    {12, 7, 0, 255, 0.0f, 1.0f, 0},   {14, 7, 0, 255, 0.0f, -1.0f, 0},  {4, 8, 0, 255, 0.0f, -1.0f, 0},
    {6, 8, 0, 255, 0.0f, 1.0f, 0},
};
// @gow1 005052cc
ChannelInput k_inputs_play[8] = {
    {16, 1, 0, 90, -1.0f, 1.0f, 0},   {16, 1, 155, 90, 0.0f, 1.0f, 0},  {17, 2, 0, 90, -1.0f, 1.0f, 0},
    {17, 2, 155, 90, 0.0f, 1.0f, 0},  {18, 3, 0, 100, 1.0f, -1.0f, 0},  {18, 3, 155, 100, 0.0f, -1.0f, 0},
    {19, 4, 0, 100, 1.0f, -1.0f, 0},  {19, 4, 155, 100, 0.0f, -1.0f, 0},
};
// @gow1 0050534c
ChannelButton k_buttons_cam[2] = {{6, 25, {}, 0}, {5, 24, {}, 0}};
// @gow1 0050535c
ChannelRange k_ranges[30] = {
    {0.0f, 1.0f, 0},  {-1.0f, 1.0f, 0}, {-1.0f, 1.0f, 0}, {-1.0f, 1.0f, 0}, {-1.0f, 1.0f, 0}, {-1.0f, 1.0f, 0},
    {-1.0f, 1.0f, 0}, {-1.0f, 1.0f, 0}, {-1.0f, 1.0f, 0}, {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},
    {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},
    {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},
    {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},  {0.0f, 1.0f, 0},
};
// @gow1 005054c4
ChannelButton k_buttons_play[21] = {
    {6, 9, {}, 0},   {6, 10, {}, 0},  {3, 11, {}, 0},  {7, 12, {}, 0},  {4, 13, {}, 0},  {6, 14, {}, 0},
    {7, 15, {}, 0},  {4, 16, {}, 0},  {6, 17, {}, 0},  {5, 18, {}, 0},  {1, 19, {}, 0},  {1, 20, {}, 0},
    {0, 21, {}, 0},  {9, 22, {}, 0},  {12, 23, {}, 0}, {10, 0, {}, 0},  {6, 25, {}, 0},  {13, 26, {}, 0},
    {15, 27, {}, 0}, {12, 28, {}, 0}, {14, 29, {}, 0},
};

template <class I, class B>
ChannelDesc desc(I* in, u32 n_in, B* bt, u32 n_bt) {
    ChannelDesc d{};
    d.inputs = addr_of(in);
    d.input_count = n_in;
    d.combos = addr_of(bt);
    d.combo_count = n_bt;
    d.codes = 0;
    d.code_count = 0;
    d.ranges = addr_of(k_ranges);
    d.channels = 30;
    return d;
}

}

ChannelDesc g_pad_desc_free = desc(k_inputs_free, 16, k_buttons_cam, 2);          // @gow1 0052bf0c
ChannelDesc g_pad_desc_viewer = desc(k_inputs_viewer, 10, k_buttons_cam, 2);      // @gow1 0052bf2c
ChannelDesc g_pad_desc_play = desc(k_inputs_play, 8, k_buttons_play, 21);         // @gow1 0052bf4c
ChannelDesc g_pad_desc_play_free = desc(k_inputs_free, 16, k_buttons_play, 21);   // @gow1 0052bf6c

}
