#pragma once
#include <atomic>
#include <cstdint>
#include <string>
#include <vector>

namespace gowc::harness {

constexpr int kProtocol = 1;
constexpr int kDefaultPort = 28771;

void start(int game);
bool enabled();

class Args {
public:
    bool has(const char* key) const;
    int64_t i64(const char* key, int64_t def = 0) const;
    double f64(const char* key, double def = 0.0) const;
    bool boolean(const char* key, bool def = false) const;
    std::string str(const char* key, const char* def = "") const;
    std::vector<std::string> str_list(const char* key) const;
    std::vector<double> num_list(const char* key) const;

    struct Impl;
    explicit Args(const Impl* impl) : impl_(impl) {}

private:
    const Impl* impl_;
};

class Reply {
public:
    Reply& set_int(const char* key, int64_t v);
    Reply& set_num(const char* key, double v);
    Reply& set_bool(const char* key, bool v);
    Reply& set_str(const char* key, const std::string& v);
    Reply& set_hex(const char* key, uint64_t v);
    Reply& set_raw(const char* key, const std::string& json);
    void fail(const std::string& message);
    bool failed() const;

    struct Impl;
    explicit Reply(Impl* impl) : impl_(impl) {}

private:
    Impl* impl_;
};

std::string json_quote(const std::string& s);
std::string json_array(const double* v, size_t n);
std::string json_array(const std::vector<std::string>& v);

enum Where { kAnyThread, kGameThread };
using Command = void (*)(const Args& in, Reply& out);
void add_command(const char* name, Where where, Command fn, const char* help);

void register_game_commands();

void game_tick();
uint64_t tick_count();
bool paused();
bool mute_now();

void on_flip(uint64_t flip_count);
void on_game_wait_ns(uint64_t ns);
void on_rsx_wait_ns(uint64_t ns);
void on_gpu_frame_ms(double ms);

bool shot_wanted(std::string& path);
void shot_done(bool ok, uint32_t width, uint32_t height);
void set_can_shoot(bool yes);

bool take_pad_script(std::string& text, bool& append);
bool script_only();

void raw_input_step(uint32_t read, uint32_t flip, uint32_t now_ms);
bool injected_key_down(uint16_t vk);
bool sample_injected_xpad(uint16_t& buttons, uint8_t& lt, uint8_t& rt,
                          int16_t& lx, int16_t& ly, int16_t& rx, int16_t& ry);

void on_log(const char* text);

class Var {
public:
    Var(const char* name, const char* env, const char* help, int def = 0);
    int get() const { return value_.load(std::memory_order_relaxed); }
    void set(int v) { value_.store(v, std::memory_order_relaxed); }
    explicit operator bool() const { return get() != 0; }

    const char* name() const { return name_; }
    const char* env() const { return env_; }
    const char* help() const { return help_; }
    Var* next() const { return next_; }

    Var(const Var&) = delete;
    Var& operator=(const Var&) = delete;

private:
    const char* name_;
    const char* env_;
    const char* help_;
    std::atomic<int> value_;
    Var* next_ = nullptr;
};

bool fixed_step();
int fixed_step_frames();
int fps_limit();
void set_loading_probe(bool (*probe)());
bool loading_now();

}
