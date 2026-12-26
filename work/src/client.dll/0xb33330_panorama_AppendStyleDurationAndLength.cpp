// src: str "%ss", "%sms" (client.dll:0xb33330), "auto", "not set", "%spx", "%s%%", "fit-children",
//      "fill-parent-flow( %s )", "height-percentage( %s )", "width-percentage( %s )", "none" (client.dll:0xb337d0);
//      panorama style-value formatting helpers in client.dll (panorama area).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast /Iwork/include.

#include <float.h>
#include "source2/panorama_fillcolor_p17.h"
#include "include/w168_style_format.h"

namespace panorama {

// src: guess - appends a percentage style value (inlined into AppendStyleLength under /Ob3)
static void AppendStylePercentHelper(CFmtStr1024* pOut, float flValue) {
    pOut->AppendFormat("%s%%", FUN_b3d570(flValue));
}

// src: guess - appends a duration in seconds ("%ss" if > 1.0f) or milliseconds ("%sms") to a style buffer
// client.dll:0xb33330 (340 B)
void AppendStyleDuration(CFmtStr1024* pOut, float flSeconds) {
    if (flSeconds > 1.0f) {
        pOut->AppendFormat("%ss", FUN_b3d570(flSeconds));
    } else {
        pOut->AppendFormat("%sms", FUN_b3d570(flSeconds * 1000.0f));
    }
}

// src: guess - appends a CUILength value (percent, pixels, fit-children, fill-parent-flow, height/width-percentage, none)
// client.dll:0xb337d0 (515 B)
void AppendStyleLength(CFmtStr1024* pOut, const CUILength& length) {
    if (length.m_eType == 2) {
        AppendStylePercentHelper(pOut, length.m_flValue);
    } else if (length.m_eType == 1) {
        if (length.m_flValue == FLT_MAX) {
            pOut->AppendFormat("auto");
        } else if (length.m_flValue == FLT_MIN) {
            pOut->AppendFormat("not set");
        } else {
            pOut->AppendFormat("%spx", FUN_b3d570(length.m_flValue));
        }
    } else if (length.m_eType == 3) {
        pOut->Append("fit-children");
    } else if (length.m_eType == 4) {
        pOut->AppendFormat("fill-parent-flow( %s )", FUN_b3d570(length.m_flValue));
    } else if (length.m_eType == 5) {
        pOut->AppendFormat("height-percentage( %s )", FUN_b3d570(length.m_flValue));
    } else if (length.m_eType == 6) {
        pOut->AppendFormat("width-percentage( %s )", FUN_b3d570(length.m_flValue));
    } else if (length.m_eType == 0) {
        pOut->AppendFormat("none");
    }
}

} // namespace panorama
