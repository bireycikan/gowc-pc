#ifdef _WIN32
#include <winsock2.h>
#include <windows.h>
#include <xinput.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#include "platform/harness/harness.h"
#include "platform/harness/internal.h"
#include "platform/harness/json.h"

namespace gowc::harness {
namespace {

std::atomic<bool> g_any_injected{false};

struct XpadSnapshot {
    bool active = false;
    uint16_t buttons = 0;
    bool has_lt = false, has_rt = false;
    uint8_t lt = 0, rt = 0;
    bool has_lx = false, has_ly = false, has_rx = false, has_ry = false;
    int16_t lx = 0, ly = 0, rx = 0, ry = 0;
};

XpadSnapshot g_active_xpad{};

struct XpadStep {
    bool flips = false;
    bool ms = false;
    uint32_t from = 0;
    uint32_t count = 1;
    uint16_t buttons = 0;
    bool has_lt = false, has_rt = false;
    uint8_t lt = 0, rt = 0;
    bool has_lx = false, has_ly = false, has_rx = false, has_ry = false;
    int16_t lx = 0, ly = 0, rx = 0, ry = 0;

    bool has_any() const {
        return buttons != 0 || has_lt || has_rt || has_lx || has_ly || has_rx || has_ry;
    }
};

struct PendingXpadBatch {
    bool replace = false;
    std::vector<XpadStep> steps;
};

struct InjectState {
    std::mutex mx;

    XpadSnapshot held_xpad{};
    std::vector<XpadStep> active_xpad_steps;
    std::vector<PendingXpadBatch> pending_xpad_batches;
};

InjectState& inject_state() {
    static InjectState* const s = new InjectState();
    return *s;
}

bool has_any_work_locked(const InjectState& s) {
    return s.held_xpad.active || !s.active_xpad_steps.empty() || !s.pending_xpad_batches.empty();
}

std::string_view trim_sv(std::string_view sv) {
    while (!sv.empty() && (sv.front() == ' ' || sv.front() == '\t' || sv.front() == '\r' || sv.front() == '\n'))
        sv.remove_prefix(1);
    while (!sv.empty() && (sv.back() == ' ' || sv.back() == '\t' || sv.back() == '\r' || sv.back() == '\n'))
        sv.remove_suffix(1);
    return sv;
}

bool ieq(std::string_view a, const char* b) {
    const size_t n = std::strlen(b);
    if (a.size() != n) return false;
    for (size_t i = 0; i < n; ++i)
        if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i])))
            return false;
    return true;
}

bool parse_step_header(const char*& p, bool& flips, bool& ms, uint32_t& from, uint32_t& count, std::string& err) {
    flips = false;
    ms = false;
    if (*p == 'f' || *p == 'F') { flips = true; ++p; }
    else if (*p == 't' || *p == 'T') { ms = true; ++p; }

    if (*p < '0' || *p > '9') {
        err = "expected step start number";
        return false;
    }
    char* e = nullptr;
    const unsigned long start_v = std::strtoul(p, &e, 10);
    if (!e || e == p) {
        err = "invalid step start number";
        return false;
    }
    from = uint32_t(start_v);
    count = 1;
    if (*e == '+') {
        ++e;
        if (*e < '0' || *e > '9') {
            err = "expected duration after '+'";
            return false;
        }
        char* e2 = nullptr;
        const unsigned long dur_v = std::strtoul(e, &e2, 10);
        if (!e2 || e2 == e || dur_v == 0) {
            err = "step duration must be >= 1";
            return false;
        }
        count = uint32_t(dur_v);
        e = e2;
    }
    if (*e != ':') {
        err = "expected ':' after step timing";
        return false;
    }
    p = e + 1;
    return true;
}

struct XpadButtonDef {
    const char* name;
    uint16_t bit;
};

constexpr XpadButtonDef kXpadCanonicalButtons[] = {
    {"a", XINPUT_GAMEPAD_A},
    {"b", XINPUT_GAMEPAD_B},
    {"x", XINPUT_GAMEPAD_X},
    {"y", XINPUT_GAMEPAD_Y},
    {"lb", XINPUT_GAMEPAD_LEFT_SHOULDER},
    {"rb", XINPUT_GAMEPAD_RIGHT_SHOULDER},
    {"ls", XINPUT_GAMEPAD_LEFT_THUMB},
    {"rs", XINPUT_GAMEPAD_RIGHT_THUMB},
    {"menu", XINPUT_GAMEPAD_START},
    {"view", XINPUT_GAMEPAD_BACK},
    {"up", XINPUT_GAMEPAD_DPAD_UP},
    {"down", XINPUT_GAMEPAD_DPAD_DOWN},
    {"left", XINPUT_GAMEPAD_DPAD_LEFT},
    {"right", XINPUT_GAMEPAD_DPAD_RIGHT},
};

bool parse_xpad_button_bit(std::string_view tok, uint16_t& bit_out) {
    static const XpadButtonDef kAll[] = {
        {"a", XINPUT_GAMEPAD_A},
        {"b", XINPUT_GAMEPAD_B},
        {"x", XINPUT_GAMEPAD_X},
        {"y", XINPUT_GAMEPAD_Y},
        {"lb", XINPUT_GAMEPAD_LEFT_SHOULDER}, {"left_shoulder", XINPUT_GAMEPAD_LEFT_SHOULDER},
        {"rb", XINPUT_GAMEPAD_RIGHT_SHOULDER}, {"right_shoulder", XINPUT_GAMEPAD_RIGHT_SHOULDER},
        {"ls", XINPUT_GAMEPAD_LEFT_THUMB}, {"l3", XINPUT_GAMEPAD_LEFT_THUMB}, {"left_thumb", XINPUT_GAMEPAD_LEFT_THUMB},
        {"rs", XINPUT_GAMEPAD_RIGHT_THUMB}, {"r3", XINPUT_GAMEPAD_RIGHT_THUMB}, {"right_thumb", XINPUT_GAMEPAD_RIGHT_THUMB},
        {"menu", XINPUT_GAMEPAD_START}, {"start", XINPUT_GAMEPAD_START},
        {"view", XINPUT_GAMEPAD_BACK}, {"back", XINPUT_GAMEPAD_BACK}, {"select", XINPUT_GAMEPAD_BACK},
        {"up", XINPUT_GAMEPAD_DPAD_UP}, {"dpad_up", XINPUT_GAMEPAD_DPAD_UP}, {"dup", XINPUT_GAMEPAD_DPAD_UP},
        {"down", XINPUT_GAMEPAD_DPAD_DOWN}, {"dpad_down", XINPUT_GAMEPAD_DPAD_DOWN}, {"ddown", XINPUT_GAMEPAD_DPAD_DOWN},
        {"left", XINPUT_GAMEPAD_DPAD_LEFT}, {"dpad_left", XINPUT_GAMEPAD_DPAD_LEFT}, {"dleft", XINPUT_GAMEPAD_DPAD_LEFT},
        {"right", XINPUT_GAMEPAD_DPAD_RIGHT}, {"dpad_right", XINPUT_GAMEPAD_DPAD_RIGHT}, {"dright", XINPUT_GAMEPAD_DPAD_RIGHT},
    };
    for (const auto& d : kAll) {
        if (ieq(tok, d.name)) {
            bit_out = d.bit;
            return true;
        }
    }
    return false;
}

bool parse_xpad_token(std::string_view raw, XpadStep& st, std::string& err) {
    const std::string_view tok = trim_sv(raw);
    if (tok.empty()) {
        err = "empty xpad input";
        return false;
    }

    const size_t eq = tok.find('=');
    if (eq != std::string_view::npos) {
        const std::string_view lhs = tok.substr(0, eq);
        const std::string_view rhs = tok.substr(eq + 1);
        int64_t val = 0;
        if (!parse_i64_str(rhs, val)) {
            err = "invalid numeric value in xpad token: " + std::string(tok);
            return false;
        }
        if (ieq(lhs, "lt") || ieq(lhs, "rt")) {
            if (val < 0 || val > 255) {
                err = "trigger value out of range (0..255): " + std::string(tok);
                return false;
            }
            if (ieq(lhs, "lt")) { st.has_lt = true; st.lt = uint8_t(val); }
            else { st.has_rt = true; st.rt = uint8_t(val); }
            return true;
        }
        if (ieq(lhs, "lx") || ieq(lhs, "ly") || ieq(lhs, "rx") || ieq(lhs, "ry")) {
            if (val < -32768 || val > 32767) {
                err = "stick axis out of range (-32768..32767): " + std::string(tok);
                return false;
            }
            if (ieq(lhs, "lx")) { st.has_lx = true; st.lx = int16_t(val); }
            else if (ieq(lhs, "ly")) { st.has_ly = true; st.ly = int16_t(val); }
            else if (ieq(lhs, "rx")) { st.has_rx = true; st.rx = int16_t(val); }
            else { st.has_ry = true; st.ry = int16_t(val); }
            return true;
        }
        err = "unknown xpad axis/trigger: " + std::string(lhs);
        return false;
    }

    if (ieq(tok, "lt")) { st.has_lt = true; st.lt = 255; return true; }
    if (ieq(tok, "rt")) { st.has_rt = true; st.rt = 255; return true; }

    if (ieq(tok, "ls_up")) { st.has_ly = true; st.ly = 32767; return true; }
    if (ieq(tok, "ls_down")) { st.has_ly = true; st.ly = -32768; return true; }
    if (ieq(tok, "ls_left")) { st.has_lx = true; st.lx = -32768; return true; }
    if (ieq(tok, "ls_right")) { st.has_lx = true; st.lx = 32767; return true; }
    if (ieq(tok, "rs_up")) { st.has_ry = true; st.ry = 32767; return true; }
    if (ieq(tok, "rs_down")) { st.has_ry = true; st.ry = -32768; return true; }
    if (ieq(tok, "rs_left")) { st.has_rx = true; st.rx = -32768; return true; }
    if (ieq(tok, "rs_right")) { st.has_rx = true; st.rx = 32767; return true; }

    uint16_t bit = 0;
    if (parse_xpad_button_bit(tok, bit)) {
        st.buttons |= bit;
        return true;
    }

    err = "unknown xpad input: " + std::string(tok);
    return false;
}

bool parse_xpad_script(const char* p, std::vector<XpadStep>& out, std::string& err) {
    out.clear();
    if (!p) return true;
    while (*p) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == ';') ++p;
        if (!*p) break;
        if (*p == '#') {
            while (*p && *p != '\r' && *p != '\n' && *p != ';') ++p;
            continue;
        }
        XpadStep st{};
        if (!parse_step_header(p, st.flips, st.ms, st.from, st.count, err)) return false;

        while (*p && *p != ';' && *p != '\r' && *p != '\n') {
            while (*p == ' ' || *p == '\t') ++p;
            if (*p == '#') {
                while (*p && *p != ';' && *p != '\r' && *p != '\n') ++p;
                break;
            }
            if (!*p || *p == ';' || *p == '\r' || *p == '\n') break;
            const char* b = p;
            while (*p && *p != ',' && *p != ';' && *p != '\r' && *p != '\n' && *p != ' ' && *p != '\t' && *p != '#') ++p;
            if (!parse_xpad_token(std::string_view(b, size_t(p - b)), st, err)) return false;
            while (*p == ' ' || *p == '\t') ++p;
            if (*p == '#') {
                while (*p && *p != ';' && *p != '\r' && *p != '\n') ++p;
                break;
            }
            if (*p == ',') ++p;
        }
        if (!st.has_any()) {
            err = "xpad script step has no inputs";
            return false;
        }
        out.push_back(st);
        if (*p == ';' || *p == '\r' || *p == '\n') ++p;
    }
    return true;
}

bool parse_xpad_buttons_list(const JsonValue* root, std::vector<std::string>& tokens, bool& present, std::string& err) {
    tokens.clear();
    present = false;
    if (!root) return true;
    const JsonValue* bv = root->find("buttons");
    if (!bv || bv->is_null()) bv = root->find("button");
    if (!bv || bv->is_null()) return true;
    present = true;

    auto split_str = [&](const std::string& s) {
        std::string_view sv(s);
        size_t pos = 0;
        while (pos <= sv.size()) {
            const size_t comma = sv.find(',', pos);
            const std::string_view part = trim_sv(comma == std::string_view::npos ? sv.substr(pos) : sv.substr(pos, comma - pos));
            if (!part.empty()) tokens.emplace_back(part);
            if (comma == std::string_view::npos) break;
            pos = comma + 1;
        }
    };

    if (bv->is_string()) {
        split_str(bv->s);
        return true;
    }
    if (bv->is_array()) {
        for (const auto& elem : bv->arr) {
            if (!elem.is_string()) {
                err = "xpad 'buttons' elements must be strings";
                return false;
            }
            split_str(elem.s);
        }
        return true;
    }
    err = "xpad 'buttons' must be a string or array of strings";
    return false;
}

bool parse_xpad_structured(const Args& in, XpadStep& st, std::string& err) {
    const JsonValue* root = args_root(in);
    std::vector<std::string> tokens;
    bool has_btn_field = false;
    if (!parse_xpad_buttons_list(root, tokens, has_btn_field, err)) return false;
    for (const auto& tok : tokens) {
        if (!parse_xpad_token(tok, st, err)) return false;
    }

    auto read_range = [&](const char* name, int64_t lo, int64_t hi, bool& flag, int64_t& val_out) -> bool {
        if (!root) return true;
        const JsonValue* v = root->find(name);
        if (!v || v->is_null()) return true;
        int64_t iv = 0;
        if (v->is_bool() || !json_to_i64(*v, iv)) {
            err = std::string(name) + " must be an integer";
            return false;
        }
        if (iv < lo || iv > hi) {
            err = std::string(name) + " out of range (" + std::to_string(lo) + ".." + std::to_string(hi) + ")";
            return false;
        }
        flag = true;
        val_out = iv;
        return true;
    };

    int64_t tmp = 0;
    if (!read_range("lt", 0, 255, st.has_lt, tmp)) return false;
    if (st.has_lt && root && root->find("lt") && !root->find("lt")->is_null()) st.lt = uint8_t(tmp);
    if (!read_range("rt", 0, 255, st.has_rt, tmp)) return false;
    if (st.has_rt && root && root->find("rt") && !root->find("rt")->is_null()) st.rt = uint8_t(tmp);
    if (!read_range("lx", -32768, 32767, st.has_lx, tmp)) return false;
    if (st.has_lx && root && root->find("lx") && !root->find("lx")->is_null()) st.lx = int16_t(tmp);
    if (!read_range("ly", -32768, 32767, st.has_ly, tmp)) return false;
    if (st.has_ly && root && root->find("ly") && !root->find("ly")->is_null()) st.ly = int16_t(tmp);
    if (!read_range("rx", -32768, 32767, st.has_rx, tmp)) return false;
    if (st.has_rx && root && root->find("rx") && !root->find("rx")->is_null()) st.rx = int16_t(tmp);
    if (!read_range("ry", -32768, 32767, st.has_ry, tmp)) return false;
    if (st.has_ry && root && root->find("ry") && !root->find("ry")->is_null()) st.ry = int16_t(tmp);
    return true;
}

void fill_xpad_reply_locked(const InjectState& s, Reply& out) {
    const XpadSnapshot& h = s.held_xpad;
    std::vector<std::string> btns;
    for (const auto& d : kXpadCanonicalButtons) {
        if (h.buttons & d.bit) btns.emplace_back(d.name);
    }
    std::string obj = "{\"active\":";
    obj += h.active ? "true" : "false";
    obj += ",\"buttons\":";
    obj += json_array(btns);
    obj += ",\"lt\":" + std::to_string(unsigned(h.lt));
    obj += ",\"rt\":" + std::to_string(unsigned(h.rt));
    obj += ",\"lx\":" + std::to_string(int(h.lx));
    obj += ",\"ly\":" + std::to_string(int(h.ly));
    obj += ",\"rx\":" + std::to_string(int(h.rx));
    obj += ",\"ry\":" + std::to_string(int(h.ry));
    obj += "}";

    size_t pending_steps = 0;
    for (const auto& b : s.pending_xpad_batches) pending_steps += b.steps.size();
    out.set_raw("held", obj)
       .set_int("steps", int64_t(s.active_xpad_steps.size() + pending_steps));
}

void cmd_xpad(const Args& in, Reply& out) {
    const JsonValue* root = args_root(in);
    const bool has_script = in.has("script");
    std::string action;
    if (!opt_str_arg(in, "action", "", action, out)) return;

    if (has_script) {
        if (!action.empty() && !ieq(action, "script")) {
            out.fail("cannot combine 'script' with action '" + action + "'");
            return;
        }
        std::string script;
        if (!opt_str_arg(in, "script", "", script, out)) return;
        bool append = false;
        if (!opt_bool_arg(in, "append", false, append, out)) return;

        std::vector<XpadStep> steps;
        std::string err;
        if (!parse_xpad_script(script.c_str(), steps, err)) {
            out.fail(err);
            return;
        }
        const size_t queued = steps.size();
        InjectState& s = inject_state();
        std::lock_guard lk(s.mx);
        if (!append) s.pending_xpad_batches.clear();
        s.pending_xpad_batches.push_back(PendingXpadBatch{!append, std::move(steps)});
        g_any_injected.store(true, std::memory_order_release);
        out.set_int("queued_steps", int64_t(queued));
        fill_xpad_reply_locked(s, out);
        return;
    }

    const bool has_any_field = in.has("buttons") || in.has("button") || in.has("lt") || in.has("rt") ||
                               in.has("lx") || in.has("ly") || in.has("rx") || in.has("ry");
    if (action.empty()) action = has_any_field ? "press" : "state";

    if (ieq(action, "state")) {
        InjectState& s = inject_state();
        std::lock_guard lk(s.mx);
        fill_xpad_reply_locked(s, out);
        return;
    }

    if (ieq(action, "clear")) {
        InjectState& s = inject_state();
        std::lock_guard lk(s.mx);
        s.held_xpad = XpadSnapshot{};
        s.active_xpad_steps.clear();
        s.pending_xpad_batches.clear();
        g_any_injected.store(true, std::memory_order_release);
        fill_xpad_reply_locked(s, out);
        return;
    }

    if (ieq(action, "release")) {
        std::vector<std::string> tokens;
        bool has_btn = false;
        std::string err;
        if (!parse_xpad_buttons_list(root, tokens, has_btn, err)) {
            out.fail(err);
            return;
        }
        InjectState& s = inject_state();
        std::lock_guard lk(s.mx);
        if (!has_btn) {
            s.held_xpad = XpadSnapshot{};
            s.active_xpad_steps.clear();
            s.pending_xpad_batches.clear();
        } else {
            for (const auto& tok : tokens) {
                uint16_t bit = 0;
                if (parse_xpad_button_bit(tok, bit)) {
                    s.held_xpad.buttons &= uint16_t(~bit);
                } else if (ieq(tok, "lt")) {
                    s.held_xpad.has_lt = false; s.held_xpad.lt = 0;
                } else if (ieq(tok, "rt")) {
                    s.held_xpad.has_rt = false; s.held_xpad.rt = 0;
                } else if (ieq(tok, "lx") || ieq(tok, "ls_left") || ieq(tok, "ls_right")) {
                    s.held_xpad.has_lx = false; s.held_xpad.lx = 0;
                } else if (ieq(tok, "ly") || ieq(tok, "ls_up") || ieq(tok, "ls_down")) {
                    s.held_xpad.has_ly = false; s.held_xpad.ly = 0;
                } else if (ieq(tok, "rx") || ieq(tok, "rs_left") || ieq(tok, "rs_right")) {
                    s.held_xpad.has_rx = false; s.held_xpad.rx = 0;
                } else if (ieq(tok, "ry") || ieq(tok, "rs_up") || ieq(tok, "rs_down")) {
                    s.held_xpad.has_ry = false; s.held_xpad.ry = 0;
                } else if (ieq(tok, "lstick")) {
                    s.held_xpad.has_lx = s.held_xpad.has_ly = false; s.held_xpad.lx = s.held_xpad.ly = 0;
                } else if (ieq(tok, "rstick")) {
                    s.held_xpad.has_rx = s.held_xpad.has_ry = false; s.held_xpad.rx = s.held_xpad.ry = 0;
                } else {
                    out.fail("unknown xpad input to release: " + tok);
                    return;
                }
            }
            s.held_xpad.active = s.held_xpad.buttons != 0 || s.held_xpad.has_lt || s.held_xpad.has_rt ||
                                 s.held_xpad.has_lx || s.held_xpad.has_ly || s.held_xpad.has_rx || s.held_xpad.has_ry;
        }
        g_any_injected.store(true, std::memory_order_release);
        fill_xpad_reply_locked(s, out);
        return;
    }

    XpadStep st{};
    std::string err;
    if (!parse_xpad_structured(in, st, err)) {
        out.fail(err);
        return;
    }

    if (ieq(action, "press")) {
        if (!st.has_any()) {
            out.fail("xpad press requires at least one button, trigger, or axis");
            return;
        }
        const bool has_ticks = in.has("ticks");
        const bool has_frames = in.has("frames");
        if (has_ticks && has_frames) {
            out.fail("specify either 'ticks' or 'frames', not both");
            return;
        }
        int64_t dur = 6;
        if (has_frames) {
            if (!req_i64_arg(in, "frames", dur, out)) return;
        } else if (has_ticks) {
            if (!req_i64_arg(in, "ticks", dur, out)) return;
        }
        if (dur < 1) {
            out.fail(has_frames ? "frames must be >= 1" : "ticks must be >= 1");
            return;
        }
        int64_t delay = 0;
        if (!opt_i64_arg(in, "delay", 0, delay, out)) return;
        if (delay < 0) {
            out.fail("delay must be >= 0");
            return;
        }
        bool append = true;
        if (!opt_bool_arg(in, "append", true, append, out)) return;

        st.flips = has_frames;
        st.from = uint32_t(delay);
        st.count = uint32_t(dur);

        InjectState& s = inject_state();
        std::lock_guard lk(s.mx);
        if (!append) s.pending_xpad_batches.clear();
        PendingXpadBatch batch;
        batch.replace = !append;
        batch.steps.push_back(st);
        s.pending_xpad_batches.push_back(std::move(batch));
        g_any_injected.store(true, std::memory_order_release);
        out.set_int("queued_steps", 1);
        fill_xpad_reply_locked(s, out);
        return;
    }

    if (ieq(action, "hold")) {
        if (!st.has_any()) {
            out.fail("xpad hold requires at least one button, trigger, or axis");
            return;
        }
        InjectState& s = inject_state();
        std::lock_guard lk(s.mx);
        s.held_xpad.buttons |= st.buttons;
        if (st.has_lt) { s.held_xpad.has_lt = true; s.held_xpad.lt = st.lt; }
        if (st.has_rt) { s.held_xpad.has_rt = true; s.held_xpad.rt = st.rt; }
        if (st.has_lx) { s.held_xpad.has_lx = true; s.held_xpad.lx = st.lx; }
        if (st.has_ly) { s.held_xpad.has_ly = true; s.held_xpad.ly = st.ly; }
        if (st.has_rx) { s.held_xpad.has_rx = true; s.held_xpad.rx = st.rx; }
        if (st.has_ry) { s.held_xpad.has_ry = true; s.held_xpad.ry = st.ry; }
        s.held_xpad.active = true;
        g_any_injected.store(true, std::memory_order_release);
        fill_xpad_reply_locked(s, out);
        return;
    }

    if (ieq(action, "set")) {
        InjectState& s = inject_state();
        std::lock_guard lk(s.mx);
        XpadSnapshot nh{};
        nh.buttons = st.buttons;
        nh.has_lt = st.has_lt; nh.lt = st.lt;
        nh.has_rt = st.has_rt; nh.rt = st.rt;
        nh.has_lx = st.has_lx; nh.lx = st.lx;
        nh.has_ly = st.has_ly; nh.ly = st.ly;
        nh.has_rx = st.has_rx; nh.rx = st.rx;
        nh.has_ry = st.has_ry; nh.ry = st.ry;
        nh.active = st.has_any();
        s.held_xpad = nh;
        g_any_injected.store(true, std::memory_order_release);
        fill_xpad_reply_locked(s, out);
        return;
    }

    out.fail("unknown xpad action: " + action);
}

void cmd_xpad_clear(const Args&, Reply& out) {
    InjectState& s = inject_state();
    std::lock_guard lk(s.mx);
    s.held_xpad = XpadSnapshot{};
    s.active_xpad_steps.clear();
    s.pending_xpad_batches.clear();
    g_any_injected.store(true, std::memory_order_release);
    fill_xpad_reply_locked(s, out);
}

}

void raw_input_step(uint32_t read, uint32_t flip, uint32_t now_ms) {
    if (!enabled()) return;
    if (!g_any_injected.load(std::memory_order_acquire)) {
        g_active_xpad = XpadSnapshot{};
        return;
    }

    InjectState& s = inject_state();
    XpadSnapshot xpad{};

    {
        std::lock_guard lk(s.mx);

        for (auto& batch : s.pending_xpad_batches) {
            if (batch.replace) s.active_xpad_steps.clear();
            for (auto& st : batch.steps) {
                st.from += st.flips ? flip : st.ms ? now_ms : read;
                s.active_xpad_steps.push_back(st);
            }
        }
        s.pending_xpad_batches.clear();

        xpad = s.held_xpad;
        std::erase_if(s.active_xpad_steps, [&](const XpadStep& st) {
            const uint32_t t = st.flips ? flip : st.ms ? now_ms : read;
            if (t >= st.from && t - st.from >= st.count) return true;
            if (t >= st.from) {
                xpad.active = true;
                xpad.buttons |= st.buttons;
                if (st.has_lt) { xpad.has_lt = true; xpad.lt = st.lt; }
                if (st.has_rt) { xpad.has_rt = true; xpad.rt = st.rt; }
                if (st.has_lx) { xpad.has_lx = true; xpad.lx = st.lx; }
                if (st.has_ly) { xpad.has_ly = true; xpad.ly = st.ly; }
                if (st.has_rx) { xpad.has_rx = true; xpad.rx = st.rx; }
                if (st.has_ry) { xpad.has_ry = true; xpad.ry = st.ry; }
            }
            return false;
        });

        g_any_injected.store(has_any_work_locked(s), std::memory_order_release);
    }

    g_active_xpad = xpad;
}

bool sample_injected_xpad(uint16_t& buttons, uint8_t& lt, uint8_t& rt,
                          int16_t& lx, int16_t& ly, int16_t& rx, int16_t& ry) {
    if (!enabled() || !g_active_xpad.active) return false;
    buttons |= g_active_xpad.buttons;
    if (g_active_xpad.has_lt) lt = g_active_xpad.lt;
    if (g_active_xpad.has_rt) rt = g_active_xpad.rt;
    if (g_active_xpad.has_lx) lx = g_active_xpad.lx;
    if (g_active_xpad.has_ly) ly = g_active_xpad.ly;
    if (g_active_xpad.has_rx) rx = g_active_xpad.rx;
    if (g_active_xpad.has_ry) ry = g_active_xpad.ry;
    return true;
}

namespace detail {

void register_input_inject_commands() {
    add_command("xpad", kAnyThread, cmd_xpad,
                "inject raw XInput controller state (press/hold/set/release/clear/state or timed script)");
    add_command("xpad_clear", kAnyThread, cmd_xpad_clear,
                "clear all injected XInput state and xpad scripts");
}

}
}
#else
#include "platform/harness/harness.h"
#include "platform/harness/internal.h"
namespace gowc::harness {
void raw_input_step(uint32_t, uint32_t, uint32_t) {}
bool sample_injected_xpad(uint16_t&, uint8_t&, uint8_t&, int16_t&, int16_t&, int16_t&, int16_t&) { return false; }
namespace detail {
void register_input_inject_commands() {}
}
}
#endif
