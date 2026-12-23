#pragma once
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

// The game's own menu artwork, read at runtime from the player's
// disc: SK.bah is the Bark 1.10 index, SK.bad the data. An entry is
// a NUL-terminated name padded to a 4-byte boundary, then offset,
// stored size and raw size (u32 each). Stored == raw means plain;
// otherwise the blob is a 0 byte, the raw size (u32), then classic
// LZSS: flag bytes LSB-first, bit 1 = literal, bit 0 = a 2-byte
// back-reference (12-bit ring position, 4-bit length + 3) into a
// zero-filled 4096-byte ring starting at 4078. Host-proven
// 2026-12-23 against the USA ISO: Menuscreen/background/splashlogo
// decode to valid BOG 1.01 + DDS. Nothing is bundled in the APK;
// any failure leaves the panel on its drawn style.
namespace game::bark {

struct Entry {
    uint32_t offset = 0, stored = 0, raw = 0;
};

inline bool Find(const uint8_t* bah, size_t bah_size, const char* name, Entry& out) {
    size_t nlen = std::strlen(name);
    for (size_t i = 0; i + nlen + 1 <= bah_size; i++) {
        if (std::memcmp(bah + i, name, nlen) != 0 || bah[i + nlen] != 0) continue;
        size_t k = (i + nlen + 1 + 3) & ~size_t(3);
        if (k + 12 > bah_size) return false;
        std::memcpy(&out.offset, bah + k, 4);
        std::memcpy(&out.stored, bah + k + 4, 4);
        std::memcpy(&out.raw, bah + k + 8, 4);
        return out.stored > 0 && out.stored <= out.raw && out.raw < 64u * 1024 * 1024;
    }
    return false;
}

inline bool Decompress(const uint8_t* data, size_t size, uint32_t raw,
                       std::vector<uint8_t>& out) {
    out.clear();
    if (size == raw) {
        out.assign(data, data + size);
        return true;
    }
    if (size < 5 || data[0] != 0) return false;
    uint32_t declared;
    std::memcpy(&declared, data + 1, 4);
    if (declared != raw) return false;
    out.reserve(raw);
    uint8_t ring[4096] = {};
    size_t r = 4078, i = 5;
    while (out.size() < raw) {
        if (i >= size) return false;
        uint8_t flags = data[i++];
        for (int b = 0; b < 8 && out.size() < raw; b++) {
            if (flags & (1u << b)) {
                if (i >= size) return false;
                uint8_t c = data[i++];
                out.push_back(c);
                ring[r] = c;
                r = (r + 1) & 4095;
            } else {
                if (i + 1 >= size) return false;
                uint32_t pos = data[i] | ((data[i + 1] & 0xf0u) << 4);
                uint32_t len = (data[i + 1] & 0x0fu) + 3;
                i += 2;
                for (uint32_t k = 0; k < len && out.size() < raw; k++) {
                    uint8_t c = ring[(pos + k) & 4095];
                    out.push_back(c);
                    ring[r] = c;
                    r = (r + 1) & 4095;
                }
            }
        }
    }
    return out.size() == raw;
}

// A .bog is a 36-byte header ("BOG 1.01") then a DDS (DXT1/DXT5).
// Decode level 0 to RGBA; false on anything unexpected.
inline bool DecodeBog(const std::vector<uint8_t>& bog, std::vector<uint8_t>& rgba,
                      uint32_t& w, uint32_t& h) {
    if (bog.size() < 36 + 128 || std::memcmp(bog.data(), "BOG ", 4) != 0) return false;
    const uint8_t* dds = bog.data() + 36;
    if (std::memcmp(dds, "DDS ", 4) != 0) return false;
    std::memcpy(&h, dds + 12, 4);
    std::memcpy(&w, dds + 16, 4);
    bool dxt5 = std::memcmp(dds + 84, "DXT5", 4) == 0;
    if (!dxt5 && std::memcmp(dds + 84, "DXT1", 4) != 0) return false;
    if (w == 0 || h == 0 || w > 1024 || h > 1024 || (w & 3) || (h & 3)) return false;
    const uint8_t* data = dds + 128;
    size_t block = dxt5 ? 16 : 8;
    if (bog.size() < 36 + 128 + size_t(w / 4) * (h / 4) * block) return false;
    auto rgb565 = [](uint16_t v, uint8_t* p) {
        uint32_t r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
        p[0] = uint8_t(r << 3 | r >> 2);
        p[1] = uint8_t(g << 2 | g >> 4);
        p[2] = uint8_t(b << 3 | b >> 2);
    };
    rgba.assign(size_t(w) * h * 4, 0);
    for (uint32_t by = 0; by < h; by += 4)
        for (uint32_t bx = 0; bx < w; bx += 4) {
            const uint8_t* blk = data + (size_t(by / 4) * (w / 4) + bx / 4) * block;
            uint8_t alpha[16];
            for (int k = 0; k < 16; k++) alpha[k] = 255;
            if (dxt5) {
                uint32_t a0 = blk[0], a1 = blk[1];
                uint64_t bits = 0;
                for (int k = 0; k < 6; k++) bits |= uint64_t(blk[2 + k]) << (8 * k);
                uint8_t table[8] = {uint8_t(a0), uint8_t(a1)};
                if (a0 > a1)
                    for (int k = 0; k < 6; k++)
                        table[2 + k] = uint8_t(((6 - k) * a0 + (k + 1) * a1) / 7);
                else {
                    for (int k = 0; k < 4; k++)
                        table[2 + k] = uint8_t(((4 - k) * a0 + (k + 1) * a1) / 5);
                    table[6] = 0;
                    table[7] = 255;
                }
                for (int k = 0; k < 16; k++) alpha[k] = table[(bits >> (3 * k)) & 7];
                blk += 8;
            }
            uint16_t c0, c1;
            std::memcpy(&c0, blk, 2);
            std::memcpy(&c1, blk + 2, 2);
            uint32_t idx;
            std::memcpy(&idx, blk + 4, 4);
            uint8_t col[4][3];
            rgb565(c0, col[0]);
            rgb565(c1, col[1]);
            if (c0 > c1) {
                for (int k = 0; k < 3; k++) {
                    col[2][k] = uint8_t((2 * col[0][k] + col[1][k]) / 3);
                    col[3][k] = uint8_t((col[0][k] + 2 * col[1][k]) / 3);
                }
            } else {
                for (int k = 0; k < 3; k++) col[2][k] = uint8_t((col[0][k] + col[1][k]) / 2);
                col[3][0] = col[3][1] = col[3][2] = 0;
            }
            for (int k = 0; k < 16; k++) {
                uint32_t ci = (idx >> (2 * k)) & 3;
                uint8_t* p = &rgba[(size_t(by + k / 4) * w + bx + k % 4) * 4];
                p[0] = col[ci][0];
                p[1] = col[ci][1];
                p[2] = col[ci][2];
                p[3] = (!dxt5 && c0 <= c1 && ci == 3) ? 0 : alpha[k];
            }
        }
    return true;
}

}  // namespace game::bark
