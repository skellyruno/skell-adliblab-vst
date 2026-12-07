#pragma once
#include <cstdint>

namespace adlib {
struct HostMidiNote {
    int channel = 0;
    int note = 0;
    float velocity = 0.f;
    bool on = false;
};

inline bool decodeHostMidiNote(const std::uint8_t* data, int size, int selectedChannel,
                               HostMidiNote& out) noexcept {
    if (data == nullptr || size != 3) return false;
    const auto status = data[0] & 0xf0;
    if (status != 0x80 && status != 0x90) return false;
    const int channel = (data[0] & 0x0f) + 1;
    if (selectedChannel != 0 && selectedChannel != channel) return false;
    if (data[1] >= 128 || data[2] >= 128) return false;
    out = {channel, data[1], data[2] * (1.f / 127.f), status == 0x90 && data[2] != 0};
    return true;
}
}
