#pragma once
#include <cstdint>
#include <vector>

#include "gpu/state.h"

namespace gpu {

// What the renderer uploads a console texture format as
enum class Host : uint8_t { BGRA8, BC1, BC2, BC3, R32F, R16Unorm, None };

struct FormatInfo {
    const char* name;
    uint8_t bits;      // per texel, 4 or 8 bytes per block for the DXT formats
    bool swizzled;     // Morton order in memory
    bool compressed;   // 4x4 blocks
    bool depth;
    Host host;
};

const FormatInfo& Format(uint32_t xbox_format);

// a D3DPixelContainer decoded
struct TextureDesc {
    uint32_t data = 0;  // guest virtual address of level 0
    uint32_t format = 0;
    uint32_t width = 1, height = 1, depth = 1, levels = 1;
    uint32_t pitch = 0;  // linear formats only
    bool cube = false;
    bool linear = false;
};

bool Describe(uint32_t header, TextureDesc& out);
bool DescribeHeader(const uint32_t w[5], TextureDesc& out);  // Describe on header words already read
bool DescribeSurface(const Surface& s, TextureDesc& out);
uint32_t LevelSize(const TextureDesc& d, uint32_t level);
uint32_t LevelOffset(const TextureDesc& d, uint32_t level);
uint32_t FaceSize(const TextureDesc& d);  // cube face stride
uint32_t TotalSize(const TextureDesc& d);

// converts one level (one face) from guest memory into what Host describes, rows tightly packed
void DecodeLevel(const TextureDesc& d, uint32_t level, uint32_t face, const uint8_t* guest, const uint32_t* palette,
                 std::vector<uint8_t>& out, uint32_t& row_pitch);

// A mip level whose mean colour is far from level 0's, or far more
// saturated, is not a filtered copy of level 0: it is uninitialised or
// foreign guest bytes. The title's DDS files often carry a partial
// chain (Hamburg paving/wall BOGs are level-0 only) while D3DX creates
// the full chain, so levels past the file's own depend on a guest-side
// mip generation this runtime cannot see; when those bytes are garbage
// the grazing-angle ground/wall samples them as rainbow noise. Means
// are R, G, B in 0..255. Authored/generated mips preserve the mean, so
// the threshold is generous.
bool MipMeanLooksGarbage(const uint32_t mean0[3], const uint32_t mean[3]);

// Mean colour alone is blind to saturated noise: random foreign bytes
// average to neutral grey (mean ~127, spread ~0) while every texel is
// vivid (mean per-texel saturation ~128), so a garbage mip can pass
// the mean test and still sample as full rainbow at grazing angles
// (0.1.34/0.1.35 device verdicts, wall/ground). A filtered mip's
// per-texel saturation never exceeds level 0's by much -- filtering
// only desaturates -- so a level far more saturated per texel than
// level 0 is foreign bytes. sats are mean (max-min) per texel, 0..255.
bool MipSatLooksGarbage(uint32_t sat0, uint32_t sat);

// mean R, G, B and mean per-texel saturation of a BGRA level
void BgraMeanSat(const uint8_t* bgra, size_t bytes, uint32_t mean[3], uint32_t& sat);

// either garbage test: mean far from level 0, or far more saturated
bool MipLevelLooksGarbage(const uint32_t mean0[3], uint32_t sat0, const uint32_t mean[3], uint32_t sat);

// Guest mip chains cannot be trusted (partial DDS chains, foreign
// bytes past the file's own levels), so every level past 0, any
// format, is regenerated from the previous level instead of
// sampled (0.1.42: P8/uncompressed kept only the threshold guard
// and a saturated-noise mip averages grey under it).
bool MipRegeneratedFromLevel0(bool compressed, uint32_t level);

// A compressed texture decodes on the CPU when the GPU has no BC
// textures, and multi-level 2D DXT decodes on the CPU on every
// GPU: a BC-native image cannot take a regenerated BGRA mip, so
// staying BC-native would sample the guest chain raw. Single-level
// and cube/3D DXT keep BC-native where the GPU has it.
bool CompressedTextureCpuDecode(bool gpu_bc, uint32_t levels, bool cube, uint32_t depth);

// A DXT1 level 0 whose mean is saturated blue with almost no red and a
// majority of blue-dominant texels is a detail/bump-shaped texture
// (luminance in the blue channel), not a diffuse picture: sampled as
// diffuse it paints paving/wall deep blue. Means are R, G, B in
// 0..255; blue of n texels are blue-dominant. Genuine blues (sky,
// water, blue-grey diffuse, blue livery) all carry real red and stay.
// Probe classification only since 0.1.35: the 0.1.34 grey remap built
// on this predicate regressed to full rainbow on device and was
// reverted whole; nothing may change pixels on this predicate until
// the strip/wall root is proven offline.
bool BlueDetailMean(uint32_t mean_r, uint32_t mean_g, uint32_t mean_b, uint32_t blue, uint32_t n);

// Foreign bytes decoded as a diffuse level 0 (the rainbow wall/
// ground that survives mip regeneration, which only replaces
// levels past 0): per-texel saturation is high while the mean
// stays grey, because the noise hues cancel. Census 0.1.44 log:
// the two offending DXT1 groups sat0 68/73 with mean spread
// 27/24, against sat0 11/8 for the same classes in the clean
// 0.1.37 session; every legitimate saturated level 0 in that
// log (signs, liveries, blue diffuse) carries its saturation
// in the mean too, sat <= spread + 32. Mean is R, G, B.
bool Level0NoiseSat(const uint32_t mean[3], uint32_t sat);
bool TileNoiseSat(const uint32_t mean[3], uint32_t sat);
// Permille of DXT blocks whose colour endpoints are ordered c0>c1
// (authored opaque ~999, foreign bytes 200-520; census 0.1.47).
uint32_t DxtEndpointOrderedPermille(const uint8_t* blocks, size_t bytes, uint32_t block_bytes,
                                    uint32_t colour_off);
// Foreign level 0 by endpoint order alone, no saturation gate: the
// 0.1.47 ground pattern was glyph/geometry bytes whose luminance
// rows survive greying (sat under the noise predicate), while
// authored opaque DXT sits at ~999 permille ordered and foreign
// bytes at 200-520 (census 0.1.47). 700 splits the two populations
// with margin on both sides.
bool Level0ForeignC0(uint32_t c0_permille);

// 0.1.53 census: the rainbow carriers are BGRA32 pixels (alpha FF
// at byte 3 of nearly every dword, smooth RGB) sitting in a DXT1
// allocation that overlaps a former linear surface. Permille of
// dwords (past the first two, an alpha ramp) whose top byte is FF;
// authored DXT1 sits far below, carrier bytes at ~1000.
uint32_t AlphaFfPermille(const uint8_t* bytes, size_t n);
bool LooksLike32bppPixels(const uint8_t* bytes, size_t n);
bool RangesOverlap(uint32_t a0, uint32_t a1, uint32_t b0, uint32_t b1);

// Readback ownership (0.1.55): on the console the GPU writes
// surface pixels into guest memory as it draws and BlockOnResource
// only waits; this backend defers the write to Sync time. By then
// the guest may have reused the pool (0.1.54 log: sync154 at
// 21.550 s wrote BGRA over 831D4000 mid level-load, carrier DXT1
// textures bound from that range at 23.466 s). The deferred write
// may only land while guest memory still holds what the backend
// last matched there (recorded sig == current sig): unchanged
// means the surface is still the guest's to read back; changed
// means CPU pixels or a reused allocation stand there now, and
// writing would destroy them.
bool ReadbackWriteOwned(uint64_t recorded_sig, uint64_t current_sig);

// Carrier mitigation (0.1.55): a DXT1 level 0 whose bytes are BGRA32
// pixels (alphaFF >= 700 permille) is not a DXT1 picture at all --
// decoding it as DXT1 is the rainbow ground/wall. Archive census
// (SK.bad, 1114 authored DXT1 incl. 46 authored-alpha with
// alpha0 >= 300 permille): authored alphaFF maxes at 500, and the
// 0.1.54 device carriers measured 904-960, so 700 sits between
// the populations with margin both ways. The bytes are a foreign
// surface, not the authored diffuse, so neither its colour nor its
// detail may show: the level uploads as flat opaque grey at the
// carrier's mean luminance (alpha >= 250 dwords; premultiplied
// edges excluded), and mips regenerate from it. Opaque, so no
// see-through holes. blocks is level 0 with row_bytes of blocks per
// row at pitch stride (rect DXT padding is not scanned). Returns
// false (grey untouched) for anything that is not a carrier.
bool Dxt1CarrierGrey(const uint8_t* blocks, size_t row_bytes, size_t pitch, size_t rows, uint8_t& grey);

// A data VA the GPU once rendered into is not forever a render
// target: the title streams textures through a reused pool, and a
// VA first seen as a 128x128 linear surface later carries a
// 128x64 DXT1 texture (0.1.42 log, data 831F4000). Excluding that
// texture from the record-time snapshot left the backend reading
// guest memory a frame late, under whatever the pool held then --
// foreign level-0 bytes on wall/ground. The exclusion therefore
// only stands while the bound shape is the shape that was
// rendered into; a different shape at the same VA is a reused
// allocation and snapshots like any other texture. Shape 0 means
// the written shape was never described: keep the old exclusion.
uint64_t TextureShapeKey(uint32_t format, uint32_t width, uint32_t height);
bool RenderTargetShapeMatches(uint64_t written_shape, const TextureDesc& d);

// The backend finds a render target by data VA alone. A swizzled
// texture whose VA was reused from a target of another size must
// not bind that target's image (a foreign picture at level 0);
// it decodes its own bytes instead. Linear and depth binds keep
// the VA-only match: they are the render-target-as-texture class
// itself (bloom chain, photo capture, shadow depth), are excluded
// from snapshotting, and may legitimately describe a sub-rect.
bool TargetBindMatches(uint32_t target_w, uint32_t target_h, const TextureDesc& d, bool compressed, bool depth);

uint32_t LinearColorFormat(uint32_t fmt);
uint32_t LinearDepthFormat(uint32_t fmt);
void SurfaceSize(const Surface& s, uint32_t& w, uint32_t& h);

// CopyRects done in guest memory, false when the formats do not allow it
bool CopySurfaceMemory(const Surface& src, const Surface& dst, uint32_t count, uint32_t rects, uint32_t points);

// the title locked a resource, the next bind re-uploads it
void MarkDirty(uint32_t resource);
uint64_t DirtyEpoch(uint32_t data_va);

// vertex declarations and pixel shader constant routing, both follow the XDK's definitions
void ParseDeclaration(VertexShader& vs);
// SetPixelShaderConstant: the stages of the current shader mapped to these registers take the values
void ApplyPixelConstants(State& s, uint32_t first, uint32_t count);
uint32_t PackColor(const std::array<float, 4>& c);

}  // namespace gpu
