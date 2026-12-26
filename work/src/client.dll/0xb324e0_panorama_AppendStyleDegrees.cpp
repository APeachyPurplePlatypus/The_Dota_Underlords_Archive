// src: str "%sdeg" (client.dll:0xb324e0)
// guess: appends an angle style value in degrees (name unknown; CStylePropertyClip::GetValueAsString uses it for
// the radial clip angles). The float -> text helper (0xb3d570) inlines at this single call site.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w168_style_format.h"

namespace panorama {

void FUN_00b324e0(CFmtStr1024* pOut, float flValue) {
    pOut->AppendFormat("%sdeg", FUN_b3d570(flValue));
}

} // namespace panorama
