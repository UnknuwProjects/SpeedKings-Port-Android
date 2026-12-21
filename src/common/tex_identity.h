#pragma once
#include <cstdint>

namespace gpu {

// A texture's durable identity is the hash of the bytes actually
// uploaded, never a hash claimed for other bytes. The record thread
// hashed guest memory before copying it to the snapshot ring, so a
// guest rewrite between hash and copy (or ring churn before the
// backend upload) cached foreign glyph bytes under the authored
// hash permanently: every later bind of the real texture hit that
// entry. Verified identity re-keys such an upload to its own bytes,
// so the authored texture uploads clean on its next bind.
inline uint64_t VerifiedTexIdentity(uint64_t claimed, uint64_t actual) {
    return actual ? actual : claimed;
}

inline bool TexIdentityMismatch(uint64_t claimed, uint64_t actual) {
    return claimed && actual && claimed != actual;
}

inline bool ShouldUploadContent(bool same_shape, uint64_t cached_sig, uint64_t identity) {
    return !same_shape || cached_sig != identity;
}

// A P8 upload whose palette header copy did not survive to the
// backend (palette_va == 0: ring churn overwrote the header copy,
// type check failed) decodes indices as grey. Caching that grey
// decode under the claimed palette hash poisons the entry: later
// binds with the valid palette hit the cache and never re-upload
// in colour (0.1.51 audit). The upload therefore carries palette
// identity 0 -- its own entry -- and the claimed palette uploads
// clean on its next bind. Non-P8 formats never read the palette,
// so their identity is untouched.
inline uint64_t PaletteIdentityForUpload(uint64_t pal_claimed, uint32_t palette_va, bool paletted) {
    return paletted && pal_claimed && !palette_va ? 0 : pal_claimed;
}

}  // namespace gpu
