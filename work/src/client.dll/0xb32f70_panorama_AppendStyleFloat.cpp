// src: FUN_b32f70; str "%f", "." through the inlined float -> text helper (client.dll:0xb32f70)
// guess: appends a plain float style value (name unknown). The float -> text helper (0xb3d570) inlines at this
// single call site; the append is the tier1 CFmtStrN<1024>::Append body.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w168_style_format.h"

namespace panorama {

void FUN_00b32f70(CFmtStr1024* pOut, float flValue) {
    pOut->Append(FUN_b3d570(flValue));
}

} // namespace panorama
