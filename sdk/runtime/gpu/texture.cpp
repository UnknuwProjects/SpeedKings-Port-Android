#include "gpu/texture.h"

#include <algorithm>
#include <bit>
#include <cstring>
#include <mutex>
#include <unordered_map>

#include "core/log.h"
#include "kernel/kernel.h"

namespace gpu {

namespace {

const FormatInfo kUnknown{"unknown", 32, false, false, false, Host::None};

struct Entry {
    uint32_t id;
    FormatInfo info;
};

// console texture formats (XDK D3DFORMAT values) and how they reach the host
const Entry kFormats[] = {
    {0x00, {"L8", 8, true, false, false, Host::BGRA8}},
    {0x01, {"AL8", 8, true, false, false, Host::BGRA8}},
    {0x02, {"A1R5G5B5", 16, true, false, false, Host::BGRA8}},
    {0x03, {"X1R5G5B5", 16, true, false, false, Host::BGRA8}},
    {0x04, {"A4R4G4B4", 16, true, false, false, Host::BGRA8}},
    {0x05, {"R5G6B5", 16, true, false, false, Host::BGRA8}},
    {0x06, {"A8R8G8B8", 32, true, false, false, Host::BGRA8}},
    {0x07, {"X8R8G8B8", 32, true, false, false, Host::BGRA8}},
    {0x0B, {"P8", 8, true, false, false, Host::BGRA8}},
    {0x0C, {"DXT1", 8, false, true, false, Host::BC1}},
    {0x0E, {"DXT3", 16, false, true, false, Host::BC2}},
    {0x0F, {"DXT5", 16, false, true, false, Host::BC3}},
    {0x10, {"LIN_A1R5G5B5", 16, false, false, false, Host::BGRA8}},
    {0x11, {"LIN_R5G6B5", 16, false, false, false, Host::BGRA8}},
    {0x12, {"LIN_A8R8G8B8", 32, false, false, false, Host::BGRA8}},
    {0x13, {"LIN_L8", 8, false, false, false, Host::BGRA8}},
    {0x16, {"LIN_R8B8", 16, false, false, false, Host::BGRA8}},
    {0x17, {"LIN_G8B8", 16, false, false, false, Host::BGRA8}},
    {0x19, {"A8", 8, true, false, false, Host::BGRA8}},
    {0x1A, {"A8L8", 16, true, false, false, Host::BGRA8}},
    {0x1B, {"LIN_AL8", 8, false, false, false, Host::BGRA8}},
    {0x1C, {"LIN_X1R5G5B5", 16, false, false, false, Host::BGRA8}},
    {0x1D, {"LIN_A4R4G4B4", 16, false, false, false, Host::BGRA8}},
    {0x1E, {"LIN_X8R8G8B8", 32, false, false, false, Host::BGRA8}},
    {0x1F, {"LIN_A8", 8, false, false, false, Host::BGRA8}},
    {0x20, {"LIN_A8L8", 16, false, false, false, Host::BGRA8}},
    {0x24, {"YUY2", 16, false, false, false, Host::BGRA8}},
    {0x25, {"UYVY", 16, false, false, false, Host::BGRA8}},
    {0x27, {"L6V5U5", 16, true, false, false, Host::BGRA8}},
    {0x28, {"V8U8", 16, true, false, false, Host::BGRA8}},
    {0x29, {"R8B8", 16, true, false, false, Host::BGRA8}},
    {0x2A, {"D24S8", 32, true, false, true, Host::R32F}},
    {0x2B, {"F24S8", 32, true, false, true, Host::R32F}},
    {0x2C, {"D16", 16, true, false, true, Host::R32F}},
    {0x2D, {"F16", 16, true, false, true, Host::R32F}},
    {0x2E, {"LIN_D24S8", 32, false, false, true, Host::R32F}},
    {0x2F, {"LIN_F24S8", 32, false, false, true, Host::R32F}},
    {0x30, {"LIN_D16", 16, false, false, true, Host::R32F}},
    {0x31, {"LIN_F16", 16, false, false, true, Host::R32F}},
    {0x32, {"L16", 16, true, false, false, Host::BGRA8}},
    {0x33, {"V16U16", 32, true, false, false, Host::BGRA8}},
    {0x35, {"LIN_L16", 16, false, false, false, Host::BGRA8}},
    {0x36, {"LIN_V16U16", 32, false, false, false, Host::BGRA8}},
    {0x37, {"LIN_L6V5U5", 16, false, false, false, Host::BGRA8}},
    {0x38, {"R5G5B5A1", 16, true, false, false, Host::BGRA8}},
    {0x39, {"R4G4B4A4", 16, true, false, false, Host::BGRA8}},
    {0x3A, {"A8B8G8R8", 32, true, false, false, Host::BGRA8}},
    {0x3B, {"B8G8R8A8", 32, true, false, false, Host::BGRA8}},
    {0x3C, {"R8G8B8A8", 32, true, false, false, Host::BGRA8}},
    {0x3D, {"LIN_R5G5B5A1", 16, false, false, false, Host::BGRA8}},
    {0x3E, {"LIN_R4G4B4A4", 16, false, false, false, Host::BGRA8}},
    {0x3F, {"LIN_A8B8G8R8", 32, false, false, false, Host::BGRA8}},
    {0x40, {"LIN_B8G8R8A8", 32, false, false, false, Host::BGRA8}},
    {0x41, {"LIN_R8G8B8A8", 32, false, false, false, Host::BGRA8}},
};

uint32_t Log2(uint32_t v) {
    uint32_t n = 0;
    while ((1u << n) < v) n++;
    return n;
}

// Morton order: bits of x, y and z interleave from the lowest, an axis drops out once its size is used up
void SwizzleMasks(uint32_t w, uint32_t h, uint32_t d, uint32_t& mx, uint32_t& my, uint32_t& mz) {
    mx = my = mz = 0;
    uint32_t bit = 1, lx = Log2(w), ly = Log2(h), lz = Log2(d);
    for (uint32_t i = 0; bit && (i < lx || i < ly || i < lz); i++) {
        if (i < lx) {
            mx |= bit;
            bit <<= 1;
        }
        if (i < ly) {
            my |= bit;
            bit <<= 1;
        }
        if (i < lz) {
            mz |= bit;
            bit <<= 1;
        }
    }
}

uint32_t Deposit(uint32_t v, uint32_t mask) {
    uint32_t r = 0;
    for (uint32_t bit = 1; mask; bit <<= 1) {
        uint32_t low = mask & (~mask + 1);
        if (v & bit) r |= low;
        mask &= mask - 1;
    }
    return r;
}

uint8_t Expand5(uint32_t v) { return uint8_t((v << 3) | (v >> 2)); }
uint8_t Expand6(uint32_t v) { return uint8_t((v << 2) | (v >> 4)); }
uint8_t Expand4(uint32_t v) { return uint8_t(v * 17); }
uint8_t Clamp255(int v) { return uint8_t(v < 0 ? 0 : v > 255 ? 255 : v); }

// one texel to B, G, R, A
void Texel(uint32_t fmt, const uint8_t* p, uint8_t* o) {
    uint16_t s16;
    std::memcpy(&s16, p, 2);
    switch (fmt) {
        case 0x00: case 0x13:
            o[0] = o[1] = o[2] = p[0];
            o[3] = 255;
            break;
        case 0x01: case 0x1B:
            o[0] = o[1] = o[2] = o[3] = p[0];
            break;
        case 0x19: case 0x1F:
            o[0] = o[1] = o[2] = 255;
            o[3] = p[0];
            break;
        case 0x1A: case 0x20:
            o[0] = o[1] = o[2] = p[0];
            o[3] = p[1];
            break;
        case 0x02: case 0x10:
            o[0] = Expand5(s16 & 31);
            o[1] = Expand5((s16 >> 5) & 31);
            o[2] = Expand5((s16 >> 10) & 31);
            o[3] = (s16 & 0x8000) ? 255 : 0;
            break;
        case 0x03: case 0x1C:
            o[0] = Expand5(s16 & 31);
            o[1] = Expand5((s16 >> 5) & 31);
            o[2] = Expand5((s16 >> 10) & 31);
            o[3] = 255;
            break;
        case 0x04: case 0x1D:
            o[0] = Expand4(s16 & 15);
            o[1] = Expand4((s16 >> 4) & 15);
            o[2] = Expand4((s16 >> 8) & 15);
            o[3] = Expand4(s16 >> 12);
            break;
        case 0x05: case 0x11:
            o[0] = Expand5(s16 & 31);
            o[1] = Expand6((s16 >> 5) & 63);
            o[2] = Expand5(s16 >> 11);
            o[3] = 255;
            break;
        case 0x06: case 0x12:
            std::memcpy(o, p, 4);
            break;
        case 0x07: case 0x1E:
            std::memcpy(o, p, 3);
            o[3] = 255;
            break;
        case 0x3A: case 0x3F:  // memory R G B A
            o[0] = p[2];
            o[1] = p[1];
            o[2] = p[0];
            o[3] = p[3];
            break;
        case 0x3B: case 0x40:  // memory A R G B
            o[0] = p[3];
            o[1] = p[2];
            o[2] = p[1];
            o[3] = p[0];
            break;
        case 0x3C: case 0x41:  // memory A B G R
            o[0] = p[1];
            o[1] = p[2];
            o[2] = p[3];
            o[3] = p[0];
            break;
        case 0x38: case 0x3D:
            o[3] = (s16 & 1) ? 255 : 0;
            o[0] = Expand5((s16 >> 1) & 31);
            o[1] = Expand5((s16 >> 6) & 31);
            o[2] = Expand5(s16 >> 11);
            break;
        case 0x39: case 0x3E:
            o[3] = Expand4(s16 & 15);
            o[0] = Expand4((s16 >> 4) & 15);
            o[1] = Expand4((s16 >> 8) & 15);
            o[2] = Expand4(s16 >> 12);
            break;
        case 0x28: case 0x17:  // two channels, low byte then high byte
            o[2] = p[0];
            o[1] = p[1];
            o[0] = p[0];
            o[3] = p[1];
            break;
        case 0x29: case 0x16:
            o[2] = p[1];
            o[1] = p[0];
            o[0] = p[0];
            o[3] = p[1];
            break;
        case 0x27: case 0x37:
            o[2] = Expand5(s16 & 31);
            o[1] = Expand5((s16 >> 5) & 31);
            o[0] = Expand6(s16 >> 10);
            o[3] = 255;
            break;
        case 0x32: case 0x35:
            o[0] = o[1] = o[2] = p[1];
            o[3] = 255;
            break;
        case 0x33: case 0x36:
            o[2] = p[1];
            o[1] = p[3];
            o[0] = 0;
            o[3] = 255;
            break;
        default:
            o[0] = o[1] = o[2] = p[0];
            o[3] = 255;
            break;
    }
}

float DepthTexel(uint32_t fmt, const uint8_t* p) {
    uint32_t v;
    uint16_t s;
    std::memcpy(&v, p, 4);
    std::memcpy(&s, p, 2);
    switch (fmt) {
        case 0x2A: case 0x2E: return float(v >> 8) / 16777215.0f;
        case 0x2C: case 0x30: return float(s) / 65535.0f;
        case 0x2B: case 0x2F: {  // unsigned, 8 bit exponent, 16 bit mantissa: a float32 missing its low bits
            uint32_t exponent = v >> 24, mantissa = (v >> 8) & 0xFFFF;
            return std::bit_cast<float>(exponent << 23 | mantissa << 7);
        }
        default: {  // unsigned, 4 bit exponent biased 7, 12 bit mantissa, over its max 511.9375
            uint32_t exponent = (s >> 12) + 120u, mantissa = s & 0xFFFu;
            return std::bit_cast<float>(exponent << 23 | mantissa << 11) / 511.9375f;
        }
    }
}

std::mutex g_dirty_lock;
std::unordered_map<uint32_t, uint64_t> g_dirty;
uint64_t g_epoch = 1;

}  // namespace

const FormatInfo& Format(uint32_t f) {
    for (auto& e : kFormats)
        if (e.id == f) return e.info;
    return kUnknown;
}

bool Describe(uint32_t header, TextureDesc& d) {
    if (!header) return false;
    // 0.1.11: header can be transient garbage (inline device slot adopted
    // mid-load, before the container exists): the texuniq probe crashed at
    // 111.972 s dereferencing one (fault guest 0xC4B4F4). Read the whole
    // container through ReadSafe; unmapped = undescribed, never a fault.
    uint32_t w[5];
    if (!mem::ReadSafe(header, w, sizeof(w))) return false;
    return DescribeHeader(w, d);
}

bool DescribeHeader(const uint32_t w[5], TextureDesc& d) {
    uint32_t common = w[0];
    uint32_t type = common & 0x70000;  // 0x40000 texture, 0x50000 surface
    if (type != 0x40000 && type != 0x50000) return false;
    // D3DPixelContainer: Common, Data, Lock, Format, Size
    uint32_t fmt = w[3], size = w[4];
    d.data = mem::VirtualFromPhysical(w[1]);
    // Format: cube bit 2, dimensions bits 4 to 7, format 8 to 15, levels 16 to 19, log2 sizes from bit 20
    d.format = (fmt >> 8) & 0xFF;
    d.cube = fmt & 4;
    uint32_t dims = (fmt >> 4) & 0xF;
    d.levels = std::max<uint32_t>((fmt >> 16) & 0xF, 1);
    if (size) {
        d.width = (size & 0xFFF) + 1;
        d.height = ((size >> 12) & 0xFFF) + 1;
        d.pitch = ((size >> 24) + 1) * 64;
        d.depth = 1;
        d.levels = 1;
        // A rect (NPOT) DXT texture carries a Size word too, but its
        // bytes are still 4x4 blocks in pitch-padded rows, not a
        // linear surface: classifying it linear excluded it from
        // the record-time snapshot (backend read guest memory a
        // frame late, address-keyed) and DecodeLevel ignored the
        // pitch, scrambling every row after the first (0.1.51
        // audit). Compressed stays compressed; pitch is the row
        // stride DecodeLevel/LevelSize honour below.
        d.linear = !Format(d.format).compressed;
    } else {
        d.width = 1u << ((fmt >> 20) & 0xF);
        d.height = 1u << ((fmt >> 24) & 0xF);
        d.depth = dims == 3 ? 1u << ((fmt >> 28) & 0xF) : 1;
        d.linear = !Format(d.format).swizzled && !Format(d.format).compressed;
        d.pitch = d.width * Format(d.format).bits / 8;
    }
    return true;
}

bool DescribeSurface(const Surface& s, TextureDesc& d) {
    if (!s.header) return false;
    return Describe(s.header, d);
}

uint32_t LevelSize(const TextureDesc& d, uint32_t level) {
    const FormatInfo& f = Format(d.format);
    if (d.linear) return d.pitch * d.height;
    uint32_t w = std::max(d.width >> level, 1u), h = std::max(d.height >> level, 1u), z = std::max(d.depth >> level, 1u);
    if (f.compressed) {
        uint32_t row = std::max(1u, (w + 3) / 4) * f.bits;
        if (level == 0 && d.pitch > row) row = d.pitch;  // rect DXT: pitch-padded block rows
        return row * std::max(1u, (h + 3) / 4) * z;
    }
    return w * h * z * f.bits / 8;
}

uint32_t LevelOffset(const TextureDesc& d, uint32_t level) {
    uint32_t off = 0;
    for (uint32_t l = 0; l < level; l++) off += LevelSize(d, l);
    return off;
}

uint32_t FaceSize(const TextureDesc& d) { return (LevelOffset(d, d.levels) + 127) & ~127u; }

uint32_t TotalSize(const TextureDesc& d) { return d.cube ? FaceSize(d) * 6 : LevelOffset(d, d.levels); }

void DecodeLevel(const TextureDesc& d, uint32_t level, uint32_t face, const uint8_t* guest, const uint32_t* palette,
                 std::vector<uint8_t>& out, uint32_t& row_pitch) {
    const FormatInfo& f = Format(d.format);
    uint32_t w = d.linear ? d.width : std::max(d.width >> level, 1u);
    uint32_t h = d.linear ? d.height : std::max(d.height >> level, 1u);
    uint32_t z = d.linear ? 1 : std::max(d.depth >> level, 1u);
    const uint8_t* src = guest + (d.cube ? face * FaceSize(d) : 0) + LevelOffset(d, level);
    if (f.compressed) {
        uint32_t bw = std::max(1u, (w + 3) / 4), bh = std::max(1u, (h + 3) / 4);
        row_pitch = bw * f.bits;
        // rect DXT rows are padded to the header pitch; reading
        // them tightly drifts every row after the first into the
        // padding (glyph scramble). Normal DXT pitch (width*bits/8)
        // is under the block row, so the max keeps it tight.
        if (level == 0 && d.pitch > row_pitch) row_pitch = d.pitch;
        out.assign(src, src + size_t(row_pitch) * bh * z);
        return;
    }
    if (f.host == Host::R32F) {
        row_pitch = w * 4;
        out.resize(size_t(row_pitch) * h * z);
        float* o = reinterpret_cast<float*>(out.data());
        uint32_t bpp = f.bits / 8;
        uint32_t mx, my, mz;
        SwizzleMasks(w, h, z, mx, my, mz);
        for (uint32_t y = 0; y < h; y++)
            for (uint32_t x = 0; x < w; x++) {
                uint32_t off = d.linear ? y * d.pitch + x * bpp : (Deposit(x, mx) | Deposit(y, my)) * bpp;
                o[y * w + x] = DepthTexel(d.format, src + off);
            }
        return;
    }
    row_pitch = w * 4;
    out.resize(size_t(row_pitch) * h * z);
    uint32_t bpp = f.bits / 8;
    if (d.format == 0x24 || d.format == 0x25) {
        // packed 4:2:2, two pixels share chroma
        bool yuy2 = d.format == 0x24;
        for (uint32_t y = 0; y < h; y++)
            for (uint32_t x = 0; x + 1 < w + 1; x += 2) {
                const uint8_t* p = src + y * d.pitch + x * 2;
                int y0 = yuy2 ? p[0] : p[1], u = yuy2 ? p[1] : p[0], y1 = yuy2 ? p[2] : p[3], v = yuy2 ? p[3] : p[2];
                for (int k = 0; k < 2 && x + uint32_t(k) < w; k++) {
                    int c = (k ? y1 : y0) - 16, dd = u - 128, e = v - 128;  // BT.601 studio range
                    uint8_t* o = &out[(y * w + x + uint32_t(k)) * 4];
                    o[2] = Clamp255((298 * c + 409 * e + 128) >> 8);
                    o[1] = Clamp255((298 * c - 100 * dd - 208 * e + 128) >> 8);
                    o[0] = Clamp255((298 * c + 516 * dd + 128) >> 8);
                    o[3] = 255;
                }
            }
        return;
    }
    if (d.linear) {
        for (uint32_t y = 0; y < h; y++)
            for (uint32_t x = 0; x < w; x++) {
                const uint8_t* p = src + y * d.pitch + x * bpp;
                uint8_t* o = &out[(y * w + x) * 4];
                if (d.format == 0x0B && palette) {
                    // palette entries are A8R8G8B8 values, memory
                    // B, G, R, A (archive proof: Ducati palette reds
                    // sit in byte 2; the guest convert at 0x6AE70
                    // rebuilds the same little-endian dword, an
                    // identity copy, not a byte reversal): out is
                    // B, G, R, A, so the entry copies plain. The
                    // 0.1.31 swap decoded warm P8 vehicles saturated
                    // blue (bluecensus 256x128 meanRGB 41 113 148).
                    uint32_t c = palette[p[0]];
                    o[0] = uint8_t(c);
                    o[1] = uint8_t(c >> 8);
                    o[2] = uint8_t(c >> 16);
                    o[3] = uint8_t(c >> 24);
                } else {
                    Texel(d.format, p, o);
                }
            }
        return;
    }
    uint32_t mx, my, mz;
    SwizzleMasks(w, h, z, mx, my, mz);
    std::vector<uint32_t> xo(w), yo(h), zo(z);
    for (uint32_t x = 0; x < w; x++) xo[x] = Deposit(x, mx);
    for (uint32_t y = 0; y < h; y++) yo[y] = Deposit(y, my);
    for (uint32_t k = 0; k < z; k++) zo[k] = Deposit(k, mz);
    for (uint32_t k = 0; k < z; k++)
        for (uint32_t y = 0; y < h; y++)
            for (uint32_t x = 0; x < w; x++) {
                const uint8_t* p = src + size_t(xo[x] | yo[y] | zo[k]) * bpp;
                uint8_t* o = &out[((size_t(k) * h + y) * w + x) * 4];
                if (d.format == 0x0B && palette) {
                    // palette entries are A8R8G8B8 values, memory
                    // B, G, R, A (archive proof: Ducati palette reds
                    // sit in byte 2; the guest convert at 0x6AE70
                    // rebuilds the same little-endian dword, an
                    // identity copy, not a byte reversal): out is
                    // B, G, R, A, so the entry copies plain. The
                    // 0.1.31 swap decoded warm P8 vehicles saturated
                    // blue (bluecensus 256x128 meanRGB 41 113 148).
                    uint32_t c = palette[p[0]];
                    o[0] = uint8_t(c);
                    o[1] = uint8_t(c >> 8);
                    o[2] = uint8_t(c >> 16);
                    o[3] = uint8_t(c >> 24);
                } else {
                    Texel(d.format, p, o);
                }
            }
}

bool MipMeanLooksGarbage(const uint32_t mean0[3], const uint32_t mean[3]) {
    auto spread = [](const uint32_t m[3]) {
        return std::max({m[0], m[1], m[2]}) - std::min({m[0], m[1], m[2]});
    };
    for (int k = 0; k < 3; k++) {
        int diff = int(mean[k]) - int(mean0[k]);
        if (diff > 56 || diff < -56) return true;
    }
    return spread(mean) > spread(mean0) + 56;
}

bool MipSatLooksGarbage(uint32_t sat0, uint32_t sat) {
    // archive census: 387 authored mip levels of the Hamburg set rise
    // at most +4.1 over level 0; foreign-byte noise levels rise +58
    // to +103. +24 sits in the middle of that gap.
    return sat > sat0 + 24;
}

void BgraMeanSat(const uint8_t* bgra, size_t bytes, uint32_t mean[3], uint32_t& sat) {
    uint64_t sum[3] = {}, satsum = 0;
    size_t n = bytes / 4;
    for (size_t i = 0; i + 3 < bytes; i += 4) {
        sum[0] += bgra[i + 2];
        sum[1] += bgra[i + 1];
        sum[2] += bgra[i];
        uint32_t hi = std::max({uint32_t(bgra[i]), uint32_t(bgra[i + 1]), uint32_t(bgra[i + 2])});
        uint32_t lo = std::min({uint32_t(bgra[i]), uint32_t(bgra[i + 1]), uint32_t(bgra[i + 2])});
        satsum += hi - lo;
    }
    for (int k = 0; k < 3; k++) mean[k] = n ? uint32_t(sum[k] / n) : 0;
    sat = n ? uint32_t(satsum / n) : 0;
}

bool MipLevelLooksGarbage(const uint32_t mean0[3], uint32_t sat0, const uint32_t mean[3], uint32_t sat) {
    return MipMeanLooksGarbage(mean0, mean) || MipSatLooksGarbage(sat0, sat);
}

bool MipRegeneratedFromLevel0(bool /*compressed*/, uint32_t level) { return level > 0; }

bool CompressedTextureCpuDecode(bool gpu_bc, uint32_t levels, bool cube, uint32_t depth) {
    return !gpu_bc || (levels > 1 && !cube && depth == 1);
}

bool BlueDetailMean(uint32_t mean_r, uint32_t mean_g, uint32_t mean_b, uint32_t blue, uint32_t n) {
    return n && mean_r < 16 && mean_g < 48 && mean_b > 80 && mean_b > 3 * mean_r + 40 && blue * 2 > n;
}

bool Level0NoiseSat(const uint32_t mean[3], uint32_t sat) {
    // Archive census 0.1.47 (5228 BOG level 0s): sat>=32 with
    // exc=sat-spread>16 greys 174 authored entries, but requiring
    // DXT endpoint order c0>c1 in <90% of blocks (authored opaque
    // median 99.9%, foreign bytes 20-52%) cuts that to 65 -- the
    // same count the old 56/+32 predicate greyed, Hamburg set 0
    // either way -- while foreign capture rises sharply (geometry
    // bytes 6%->~78%, font atlas ~30%->~50%). The 0.1.46 log's
    // remaining rainbow carrier sat under 56, so the old threshold
    // alone could never catch it.
    uint32_t spread = std::max({mean[0], mean[1], mean[2]}) - std::min({mean[0], mean[1], mean[2]});
    return sat >= 32 && sat > spread + 16;
}

bool TileNoiseSat(const uint32_t mean[3], uint32_t sat) {
    // Partial contamination (a foreign patch on an authored ground
    // texture) is invisible to whole-texture statistics at <=25%
    // coverage; per-32x32-tile greying at 40/+16 damages 0.20% of
    // authored ground-like tiles (0.09% Hamburg) and catches
    // 42-100% of foreign tiles by source (census 0.1.47).
    uint32_t spread = std::max({mean[0], mean[1], mean[2]}) - std::min({mean[0], mean[1], mean[2]});
    return sat >= 40 && sat > spread + 16;
}

uint32_t DxtEndpointOrderedPermille(const uint8_t* blocks, size_t bytes, uint32_t block_bytes,
                                    uint32_t colour_off) {
    if (!blocks || !block_bytes || bytes < block_bytes) return 1000;
    uint64_t ordered = 0, n = 0;
    for (size_t i = 0; i + block_bytes <= bytes; i += block_bytes) {
        uint32_t c0 = blocks[i + colour_off] | (uint32_t(blocks[i + colour_off + 1]) << 8);
        uint32_t c1 = blocks[i + colour_off + 2] | (uint32_t(blocks[i + colour_off + 3]) << 8);
        if (c0 > c1) ordered++;
        n++;
    }
    return n ? uint32_t(ordered * 1000 / n) : 1000;
}

bool Level0ForeignC0(uint32_t c0_permille) { return c0_permille < 700; }

uint32_t AlphaFfPermille(const uint8_t* bytes, size_t n) {
    size_t dwords = n / 4;
    if (dwords <= 2) return 0;
    size_t ff = 0;
    for (size_t i = 2; i < dwords; i++)
        if (bytes[i * 4 + 3] == 0xFF) ff++;
    return uint32_t(ff * 1000 / (dwords - 2));
}

bool LooksLike32bppPixels(const uint8_t* bytes, size_t n) {
    return n >= 256 && AlphaFfPermille(bytes, n) >= 900;
}

bool RangesOverlap(uint32_t a0, uint32_t a1, uint32_t b0, uint32_t b1) {
    return a0 < b1 && b0 < a1;
}

bool ReadbackWriteOwned(uint64_t recorded_sig, uint64_t current_sig) {
    return recorded_sig && recorded_sig == current_sig;
}

bool Dxt1CarrierGrey(const uint8_t* blocks, size_t row_bytes, size_t pitch, size_t rows, uint8_t& grey) {
    if (!blocks || row_bytes < 8 || pitch < row_bytes || !rows) return false;
    if (row_bytes * rows < 256) return false;
    size_t dwords = 0, ff = 0, seen = 0;
    uint64_t lum = 0, lum_n = 0;
    for (size_t y = 0; y < rows; y++) {
        const uint8_t* row = blocks + y * pitch;
        for (size_t i = 0; i + 4 <= row_bytes; i += 4, seen++) {
            if (seen < 2) continue;  // alpha ramp at the head, as AlphaFfPermille
            dwords++;
            if (row[i + 3] == 0xFF) ff++;
            if (row[i + 3] >= 250) {
                lum += (299u * row[i + 2] + 587u * row[i + 1] + 114u * row[i]) / 1000;
                lum_n++;
            }
        }
    }
    if (!dwords || ff * 1000 / dwords < 700 || !lum_n) return false;
    grey = uint8_t((lum + lum_n / 2) / lum_n);
    return true;
}

uint64_t TextureShapeKey(uint32_t format, uint32_t width, uint32_t height) {
    // levels stay out: a texture rendered into through its level-0
    // surface describes more levels than the surface did
    return (uint64_t(format) << 48) ^ (uint64_t(width) << 32) ^ (uint64_t(height) << 16) ^ 1;
}

bool RenderTargetShapeMatches(uint64_t written_shape, const TextureDesc& d) {
    return !written_shape ||
           written_shape == TextureShapeKey(d.format, d.width, d.height);
}

bool TargetBindMatches(uint32_t target_w, uint32_t target_h, const TextureDesc& d, bool compressed, bool depth) {
    if (compressed || d.cube || d.depth != 1) return false;
    if (d.linear || depth) return true;
    return target_w == d.width && target_h == d.height;
}

uint32_t LinearColorFormat(uint32_t f) {
    switch (f) {
        case 0x06: return 0x12;
        case 0x07: return 0x1E;
        case 0x05: return 0x11;
        case 0x02: return 0x10;
        case 0x03: return 0x1C;
        default: return Format(f).swizzled ? 0x1E : (f ? f : 0x1E);
    }
}

uint32_t LinearDepthFormat(uint32_t f) {
    switch (f) {
        case 0x2A: return 0x2E;
        case 0x2B: return 0x2F;
        case 0x2C: return 0x30;
        case 0x2D: return 0x31;
        default: return Format(f).depth ? f : 0x2E;
    }
}

void SurfaceSize(const Surface& s, uint32_t& w, uint32_t& h) {
    TextureDesc d;
    if (Describe(s.header, d)) {
        w = d.width;
        h = d.height;
    } else {
        w = 640;
        h = 480;
    }
}

void MarkDirty(uint32_t res) {
    if (!res) return;
    uint32_t raw = 0;  // 0.1.12: garbage header must not fault (ReadSafe)
    if (!mem::ReadSafe(res + 4, &raw, 4)) return;
    uint32_t data = mem::VirtualFromPhysical(raw);
    std::lock_guard<std::mutex> lock(g_dirty_lock);
    g_dirty[data] = ++g_epoch;
}

uint64_t DirtyEpoch(uint32_t data) {
    std::lock_guard<std::mutex> lock(g_dirty_lock);
    auto it = g_dirty.find(data);
    return it == g_dirty.end() ? 0 : it->second;
}

bool CopySurfaceMemory(const Surface& src, const Surface& dst, uint32_t count, uint32_t rects, uint32_t points) {
    TextureDesc a, b;
    if (!DescribeSurface(src, a) || !DescribeSurface(dst, b)) return false;
    const FormatInfo &fa = Format(a.format), &fb = Format(b.format);
    // DXT copies whole 4x4 blocks, rows of blocks in memory
    bool block = fa.compressed;
    if (block != fb.compressed || (block && a.format != b.format) || fa.bits != fb.bits || fa.bits < 8) return false;
    uint32_t bpp = block ? fa.bits : fa.bits / 8, u = block ? 4 : 1;
    uint32_t ax, ay, az, bx, by, bz;
    SwizzleMasks(a.width, a.height, 1, ax, ay, az);
    SwizzleMasks(b.width, b.height, 1, bx, by, bz);
    auto addr = [&](const TextureDesc& d, uint32_t mx, uint32_t my, uint32_t x, uint32_t y) {
        if (block) return d.data + (y * ((d.width + 3) / 4) + x) * bpp;
        return d.data + (d.linear ? y * d.pitch + x * bpp : (Deposit(x, mx) | Deposit(y, my)) * bpp);
    };
    int32_t aw = int32_t((a.width + u - 1) / u), ah = int32_t((a.height + u - 1) / u);
    int32_t bw = int32_t((b.width + u - 1) / u), bh = int32_t((b.height + u - 1) / u);
    uint32_t n = count && rects ? count : 1;
    for (uint32_t i = 0; i < n; i++) {
        int32_t x0 = 0, y0 = 0, x1 = int32_t(a.width), y1 = int32_t(a.height), dx = 0, dy = 0;
        if (count && rects) {
            uint32_t r = rects + i * 16;
            x0 = int32_t(kernel::R32(r));
            y0 = int32_t(kernel::R32(r + 4));
            x1 = int32_t(kernel::R32(r + 8));
            y1 = int32_t(kernel::R32(r + 12));
            dx = x0;
            dy = y0;
        }
        if (points) {
            dx = int32_t(kernel::R32(points + i * 8));
            dy = int32_t(kernel::R32(points + i * 8 + 4));
        }
        int32_t U = int32_t(u);
        x0 /= U, y0 /= U, dx /= U, dy /= U, x1 = (x1 + U - 1) / U, y1 = (y1 + U - 1) / U;
        for (int32_t y = std::max(y0, 0); y < std::min(y1, ah); y++)
            for (int32_t x = std::max(x0, 0); x < std::min(x1, aw); x++) {
                int32_t tx = dx + x - x0, ty = dy + y - y0;
                if (tx < 0 || ty < 0 || tx >= bw || ty >= bh) continue;
                std::memcpy(kernel::HostPtr(addr(b, bx, by, uint32_t(tx), uint32_t(ty))),
                            kernel::HostPtr(addr(a, ax, ay, uint32_t(x), uint32_t(y))), bpp);
            }
    }
    MarkDirty(dst.header);
    return true;
}

// declarations

static uint32_t TypeSize(uint32_t t) {
    uint32_t kind = t & 15, count = (t >> 4) & 15;
    switch (kind) {
        case 0: return 4;                // D3DCOLOR
        case 1: case 5: return 2 * count;  // shorts
        case 2: return 4 * count;        // floats
        case 4: return count;            // bytes
        case 6: return 4;                // packed 11:11:10
        default: return 4 * count;
    }
}

void ParseDeclaration(VertexShader& vs) {
    int stream = 0;
    uint32_t offset = 0;
    vs.stream_stride.fill(0);
    for (size_t i = 0; i < vs.decl.size(); i++) {
        uint32_t t = vs.decl[i];
        if (t == 0xFFFFFFFF) break;  // D3DVSD_END
        uint32_t kind = t >> 29;
        if (kind == 1) {  // STREAM
            if (t & (1u << 28)) continue;  // tessellator stream
            vs.stream_stride[size_t(stream)] = std::max(vs.stream_stride[size_t(stream)], offset);
            stream = int(t & 15);
            offset = vs.stream_stride[size_t(stream)];
        } else if (kind == 2) {  // STREAMDATA
            if (t & (1u << 28)) {
                // SKIP counts dwords, SKIPBYTES bytes
                uint32_t n = (t >> 16) & 0xFF;
                offset += (t & (1u << 27)) ? n : n * 4;
            } else {
                uint32_t reg = t & 15, type = (t >> 16) & 0xFF;
                if (type != 0x02) vs.inputs[reg] = {stream, offset, type};  // 0x02 D3DVSDT_NONE
                offset += type == 0x02 ? 0 : TypeSize(type);
            }
        } else if (kind == 4) {  // CONSTMEM
            uint32_t count = (t >> 25) & 15, reg = t & 0xFF;
            for (uint32_t c = 0; c < count && i + 4 < vs.decl.size(); c++) {
                std::array<float, 4> v;
                std::memcpy(v.data(), &vs.decl[i + 1], 16);
                vs.constants.push_back({reg + c, v});
                i += 4;
            }
        }
    }
    vs.stream_stride[size_t(stream)] = std::max(vs.stream_stride[size_t(stream)], offset);
}

// pixel shader constants

uint32_t PackColor(const std::array<float, 4>& c) {
    auto q = [](float v) { return uint32_t(std::clamp(v, 0.0f, 1.0f) * 255.0f + 0.5f); };
    return q(c[3]) << 24 | q(c[0]) << 16 | q(c[1]) << 8 | q(c[2]);
}

// PSC0Mapping and PSC1Mapping give each combiner stage the D3D constant its C0 and C1 read,
// PSFinalCombinerConstants does the same for the final combiner. 0xF leaves the literal in place.
void ApplyPixelConstants(State& s, uint32_t first, uint32_t count) {
    if (!s.ps) return;
    const uint32_t* d = s.ps->def;
    uint32_t c0map = d[57], c1map = d[58], fmap = d[59];
    auto mine = [&](uint32_t m) { return m >= first && m < first + count && m < 8; };
    for (uint32_t i = 0; i < 8; i++) {
        uint32_t m0 = (c0map >> (i * 4)) & 0xF, m1 = (c1map >> (i * 4)) & 0xF;
        if (mine(m0)) s.simple[(kMPsConstant0 >> 2) + i] = PackColor(s.psc[m0]);
        if (mine(m1)) s.simple[(kMPsConstant1 >> 2) + i] = PackColor(s.psc[m1]);
    }
    uint32_t f0 = fmap & 0xF, f1 = (fmap >> 4) & 0xF;
    if (mine(f0)) s.simple[kMPsFinalConstant0 >> 2] = PackColor(s.psc[f0]);
    if (mine(f1)) s.simple[kMPsFinalConstant1 >> 2] = PackColor(s.psc[f1]);
}

}  // namespace gpu
