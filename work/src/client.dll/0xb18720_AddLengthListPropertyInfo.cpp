// src: called six times by CCarousel::GetDebugPropertyInfo (client.dll:0xb17b90, RTTI .?AVCCarousel@panorama@@); str ",".
//      guess: the function names.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/panorama_panel2d.h"
#include "../../include/source2/panorama/iuipanelstyle.h"
#include "../../include/source2/panorama/debug_property_output.h"
#include "../../include/source2/tier1/fmtstr.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>

namespace panorama {

void AppendLength(CFmtStr1024* pOut, const CUILength& length); // src: client.dll:0xb337d0

const int k_nLengthTypePixels = 1; // src: client.dll:0xb1883a

inline int RoundFloatToInt(float fl) {
    return _mm_cvtss_si32(_mm_load_ss(&fl));
}

// A length in pixels at another scale: a whole number of pixels stays whole, and a line of one pixel does not get thinner.
inline void ScalePixels(CUILength& length, float flScale) {
    if (length.m_eType != k_nLengthTypePixels || length.m_flValue == FLT_MAX || length.m_flValue == FLT_MIN)
        return;
    if (fabsf(1.0f - fabsf(length.m_flValue)) < 0.1f && flScale < 1.0f)
        return;
    if (fabsf(length.m_flValue - (float)RoundFloatToInt(length.m_flValue)) < 0.001f)
        length.m_flValue = (float)RoundFloatToInt(length.m_flValue * flScale);
    else
        length.m_flValue = length.m_flValue * flScale;
}

// client.dll:0xb18720
void AddLengthListPropertyInfo(CUtlVector<DebugPropertyOutput_t*>* pvecProperties, const char* pchName,
                               const CUtlVector<CUILength>& vecLengths, float flScale) {
    if (vecLengths.Count() == 0)
        return;

    CFmtStr1024 strValue;
    const char* pchSeparator = "";
    for (int i = 0; i < vecLengths.Count(); ++i) {
        strValue.Append(pchSeparator);
        CUILength length = vecLengths[i];
        ScalePixels(length, flScale);
        AppendLength(&strValue, length);
        pchSeparator = ",";
    }
    pvecProperties->AddToTail(new DebugPropertyOutput_t(pchName, strValue));
}

} // namespace panorama
