#pragma once
#include <cstdint>

namespace gowc::platform::window {

bool create(uint32_t width = 1280, uint32_t height = 720);

bool exists();
bool offscreen();
void* hwnd();
void client_size(uint32_t& width, uint32_t& height);
bool fullscreen();
void set_fullscreen(bool on);
void set_window_size(uint32_t width, uint32_t height);
bool has_focus();

void set_status(const wchar_t* status);

using MessageHook = bool (*)(void* hwnd, uint32_t msg, uintptr_t wparam, intptr_t lparam, intptr_t* result);
void add_message_hook(MessageHook hook);

void set_close_handler(void (*handler)());
void request_close();

#ifndef _WIN32
bool vulkan_instance_extensions(const char* const*& out_exts, uint32_t& out_count);
bool create_vulkan_surface(void* vk_instance, uint64_t* out_surface);
void* vulkan_get_instance_proc_addr();
struct LinuxGamepadState {
    bool connected = false;
    uint16_t buttons = 0;
    uint8_t lt = 0, rt = 0;
    int16_t lx = 0, ly = 0, rx = 0, ry = 0;
};
bool poll_gamepad(LinuxGamepadState& out);
void set_gamepad_rumble(uint16_t left, uint16_t right);
#endif

}
