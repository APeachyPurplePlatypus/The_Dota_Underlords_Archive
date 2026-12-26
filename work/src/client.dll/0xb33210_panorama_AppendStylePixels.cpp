// src: FUN_b33210; str "auto", "not set", "%spx" (panorama style-length formatting, client.dll:0xb33210)
// Appends a pixel float to a panorama style buffer; FLT_MAX means "auto", FLT_MIN means unset.
// Compiler: MSVC 14.29.30037 (--profile valve), flags /fp:fast (panorama area).
#include <float.h>
#include "../../include/source2/panorama_style_border.h"

namespace panorama {

// src: client.dll:0xb3d570 (float -> trimmed decimal text in a static buffer)
const char* FUN_b3d570(float flValue);

// client.dll:0xb33210
void FUN_b33210(CStyleBufferString* pOut, float flValue)
{
    if (flValue == FLT_MAX) {
        pOut->AppendString("auto");
        return;
    }
    if (flValue == FLT_MIN) {
        pOut->AppendString("not set");
        return;
    }
    pOut->AppendString("%spx", FUN_b3d570(flValue));
}

} // namespace panorama
