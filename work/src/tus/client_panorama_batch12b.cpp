// Reconstructed Source 2 panorama batch 12b (gem-w1, r6)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_panel2d.h"
#include "source2/panorama_style_bgimage.h"
#include "source2/panorama_style_props_p19.h"

namespace panorama {

// =============================================================================
// 1-2. CBackgroundImageLayer merge & apply-if-url
//      client.dll:0xb53c60 (147 B), 0xb53d00 (87 B)
// =============================================================================
void CBackgroundImageLayer::MergeInto(CBackgroundImageLayer* pTarget) const {
    if (pTarget->m_nLoadState == 0) {
        pTarget->m_strUrl.CopyFrom(m_strUrl);
        pTarget->m_nLoadState = m_nLoadState;
    }
    if (!pTarget->m_Position.m_ePosXOrigin || pTarget->m_Position.m_PosX.m_eUnits == 0 ||
        !pTarget->m_Position.m_ePosYOrigin || pTarget->m_Position.m_PosY.m_eUnits == 0) {
        pTarget->m_Position = m_Position;
    }
    if (pTarget->m_Width.m_eUnits == 0 && pTarget->m_Height.m_eUnits == 0) {
        pTarget->m_Width = m_Width;
        pTarget->m_Height = m_Height;
        pTarget->m_bSizeCoverOrContain = m_bSizeCoverOrContain;
    }
    if (!pTarget->m_Repeat.m_eX || !pTarget->m_Repeat.m_eY) {
        pTarget->m_Repeat = m_Repeat;
    }
}

void CBackgroundImageLayer::ApplyIfUrl(IUIPanel* pPanel) const {
    if (m_nLoadState == 2 && m_strUrl.m_pString && m_strUrl.m_pString[0] != '\0') {
        pPanel->RegisterForReadyEvents(true);
        if (pPanel->BReadyForDisplay()) {
            ApplyUrlHelper(pPanel);
        }
    }
}

} // namespace panorama
