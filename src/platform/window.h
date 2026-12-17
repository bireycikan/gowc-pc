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


}
