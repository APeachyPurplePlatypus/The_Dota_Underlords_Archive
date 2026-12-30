// src: RTTI (.?AVCStylePropertyExitSound@panorama@@), str ", ", "\"%s\"" (client.dll:0xb4a0d0)
// panorama::CStylePropertyExitSound::GetValueAsString (client.dll:0xb4a0d0, 174 B). Panorama area recipe:
// 14.29.30037 valve /fp:fast.
#include "include/w162_panorama_style_strings.h"

namespace panorama {

void CStylePropertyExitSound::GetValueAsString(CFmtStr1024* pOut) const {
    const CStyleUtlString* pEnd = m_vecSounds.Base() + m_vecSounds.Count();
    for (const CStyleUtlString* pSound = m_vecSounds.Base(); pSound != pEnd; ++pSound) {
        if (pOut->Length())
            pOut->Append(", ");
        pOut->AppendFormat("\"%s\"", pSound->Get());
    }
}

} // namespace panorama
