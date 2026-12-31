// src: RTTI (.?AVCLabel@panorama@@; client.dll:0xb10ba0, 355 B).
#include <math.h>
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/iuitextlayout.h"

namespace panorama {

int CLabel::MeasureTextWidth(const char* pchText) {
    float flWidth = m_pPanel->GetActualLayoutWidth();
    float flHeight = m_pPanel->GetActualRenderHeight();

    float flPadL, flPadT, flPadR, flPadB;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flWidth, flHeight, false, &flPadL, &flPadT, &flPadR, &flPadB);

    IUITextLayout* pLayout = CreateTextLayout(512000000.0f, flHeight - flPadT - flPadB, false, pchText, 0.0f);
    flWidth = 0.0f;
    if (pLayout) {
        pLayout->GetSize(&flWidth, &flHeight);
        g_pUIEngine->FreeTextLayout(pLayout);
    }
    return (int)ceil((double)flWidth);
}

} // namespace panorama
