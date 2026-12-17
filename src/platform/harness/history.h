#pragma once
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace gowc::harness {

struct CommandRecord {
    enum State : uint8_t { kRunning, kDone, kFailed };
    uint64_t seq;
    uint64_t tick;
    uint64_t frame;
    uint32_t count;
    State state;
    char cmd[32];
    char request[200];
};

constexpr size_t kCommandHistoryCap = 32;

uint64_t command_received(std::string_view cmd, std::string_view request_line);
void command_finished(uint64_t seq, bool ok);

size_t command_history(CommandRecord* out, size_t max);

}
