#include "../Source/dsp/HostMidiNote.h"
#include <array>
#include <cassert>

int main() {
    adlib::HostMidiNote out;
    std::array<std::uint8_t, 3> packet{};
    for (int ch = 1; ch <= 16; ++ch) {
        packet = {static_cast<std::uint8_t>(0x90 + ch - 1), 39, 127};
        assert(adlib::decodeHostMidiNote(packet.data(), 3, 0, out));
        assert(out.channel == ch && out.note == 39 && out.on && out.velocity == 1.f);
        assert(adlib::decodeHostMidiNote(packet.data(), 3, ch, out));
        for (int velocity = 1; velocity < 127; ++velocity) {
            packet[2] = static_cast<std::uint8_t>(velocity);
            assert(adlib::decodeHostMidiNote(packet.data(), 3, ch, out));
            assert(out.on && out.velocity == velocity * (1.f / 127.f));
        }
        assert(!adlib::decodeHostMidiNote(packet.data(), 3, ch % 16 + 1, out));
        packet[2] = 0;
        assert(adlib::decodeHostMidiNote(packet.data(), 3, ch, out) && !out.on);
        packet[0] = static_cast<std::uint8_t>(0x80 + ch - 1);
        packet[2] = 64;
        assert(adlib::decodeHostMidiNote(packet.data(), 3, ch, out) && !out.on);
    }
    std::array<std::uint8_t, 4096> sysex{};
    sysex.front() = 0xf0;
    sysex.back() = 0xf7;
    assert(!adlib::decodeHostMidiNote(sysex.data(), sysex.size(), 0, out));
    for (int n = 0; n < 3; ++n) assert(!adlib::decodeHostMidiNote(packet.data(), n, 0, out));
    assert(!adlib::decodeHostMidiNote(nullptr, 3, 0, out));
    packet = {0xb0, 64, 100};
    assert(!adlib::decodeHostMidiNote(packet.data(), 3, 0, out));
    packet = {0x90, 128, 1};
    assert(!adlib::decodeHostMidiNote(packet.data(), 3, 0, out));
    packet = {0x90, 64, 255};
    assert(!adlib::decodeHostMidiNote(packet.data(), 3, 0, out));
}
