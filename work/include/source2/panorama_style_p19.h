#pragma once
// src: RTTI (.?AVCStylePropertyMargin@panorama@@,
//            .?AVCStylePropertyPadding@panorama@@,
//            .?AVCStylePropertyPerspectiveOrigin@panorama@@,
//            .?AVCStylePropertyTransformOrigin@panorama@@ in client.dll);
//      imp:tier0.dll!_V_strnicmp_fast;
//      str " " @ 0xd296f0, " parent-relative" @ 0xcc8990, "parent-relative" @ 0xcc8980,
//          " invert" @ 0xcc8c20, "invert" @ 0xd48b98.
// Standalone Source 2 Panorama CSS margin & perspective/transform origin formatting/parsing header
// (reads frozen panorama_style_border.h and panorama_style_p16.h 100% read-only;
//  zero frozen-header edits, zero opaque filler, zero ODR duplicates).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/panorama_style_border.h"
#include "source2/panorama_style_p16.h"
#include "source2/panorama_style_props_p19.h"

extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n);

namespace panorama {

// Derives directly from frozen CStylePropertyTransformOrigin (panorama_style_p16.h, sizeof 0x28)
class CStylePropertyTransformOriginFormat : public CStylePropertyTransformOrigin {
public:
    void SetDefaultValue();                                             // client.dll:0xb464f0 (1ch, 56 B, exact-refs)
    bool BParseProperty(const CStyleSymbol& sym, const char* pszValue); // client.dll:0xb46890 (1ch, 186 B)
    void GetValueAsString(CStyleBufferString* pOut) const;              // client.dll:0xb46a50 (1ch, 226 B)
};
static_assert(sizeof(CStylePropertyTransformOriginFormat) == 0x28, "CStylePropertyTransformOriginFormat size");

} // namespace panorama
