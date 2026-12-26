#pragma once
// src: RTTI (.?AVCStyleProperty@panorama@@, .?AVCStylePropertyBorderRadius@panorama@@,
//            .?AVCStylePropertyBackgroundColor@panorama@@);
//      verified against client.dll:0xb517b0, 0xb51640.
// Standalone Source 2 Panorama style property factory header
// (reads frozen panorama_style_border.h, panorama_fillcolor_p17.h 100% read-only;
//  zero frozen-header edits, zero pad virtuals, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_style_border.h"
#include "source2/panorama_fillcolor_p17.h"

namespace panorama {

extern void* PanoramaStyleAlloc(size_t nSize); // src: client.dll:0x8d90d0
extern CStyleSymbol g_SymBackgroundColor;      // src: client.dll:0x1122c3f

CStyleProperty* CreateStylePropertyBorderRadius();    // 0xb517b0 (121 B)
CStyleProperty* CreateStylePropertyBackgroundColor(); // 0xb51640 (71 B)

} // namespace panorama
