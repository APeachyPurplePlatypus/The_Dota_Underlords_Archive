// src: RTTI (.?AVCStylePropertyImageShadow@panorama@@), str " " (client.dll:0xb49c80)
// panorama::CStylePropertyImageShadow::GetValueAsString (client.dll:0xb49c80, 402 B). Panorama area recipe:
// 14.29.30037 valve /fp:fast.
#include "include/w162_panorama_style_strings.h"

namespace panorama {

void CStylePropertyImageShadow::GetValueAsString(CFmtStr1024* pOut) const {
    FUN_00b337d0(pOut, m_HorizOffset);
    pOut->Append(" ");
    FUN_00b337d0(pOut, m_VertOffset);
    pOut->Append(" ");
    FUN_00b337d0(pOut, m_BlurRadius);
    pOut->Append(" ");
    FUN_00b32f70(pOut, m_flStrength);
    pOut->Append(" ");
    FUN_00b325a0(pOut, m_Color);
}

} // namespace panorama
