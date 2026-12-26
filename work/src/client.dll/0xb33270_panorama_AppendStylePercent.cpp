// src: str "%s%%" (client.dll:0xb33270)
// guess: appends a percentage style value (name unknown). The float -> text helper (0xb3d570) inlines at this
// single call site.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include "include/w168_style_format.h"

namespace panorama {

void FUN_00b33270(CFmtStr1024* pOut, float flValue) {
    pOut->AppendFormat("%s%%", FUN_b3d570(flValue));
}

} // namespace panorama
