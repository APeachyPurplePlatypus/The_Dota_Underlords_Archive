// src: RTTI (.?AVCRenderPanel@panorama@@, .?AVCUI_Canvas@@); vtable slot 3 (Paint) of CRenderPanel (client.dll:0xb61070).
// panorama::CRenderPanel::Paint (client.dll:0xb61070, 675 B, 3 chunks).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.

#include "source2/client_ui_canvas.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama/movie_player.h"

namespace panorama {

// client.dll:0xb61070 (chained, 675 B)
void CRenderPanel::Paint()
{
    CPanel2D::Paint();
    if (!m_pRenderTexture || !m_pPanel->IsVisible() || m_pPanel->IsTransparent())
        return;

    uint8_t unFlags = m_unRenderFlags;
    if ((unFlags & 0x06) == 0 && IsSceneReady()) {
        unFlags |= 0x02;
    }

    float flRenderWidth = UIPanel()->GetActualRenderWidth();
    float flRenderHeight = UIPanel()->GetActualRenderHeight();

    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(
        flRenderWidth, flRenderHeight, true,
        &flPadLeft, &flPadTop, &flPadRight, &flPadBottom);

    UIPanel()->UIRenderEngine()->DrawRenderTexture(
        m_pRenderTexture,
        UIPanel()->GetActualXOffset(),
        UIPanel()->GetActualYOffset(),
        UIPanel()->GetActualXOffset() + flRenderWidth,
        UIPanel()->GetActualYOffset() + flRenderHeight,
        flPadLeft, flPadRight, flPadTop, flPadBottom,
        unFlags);

    if ((unFlags & 0x02) != 0) {
        SetRepaint(0);
    }
}

} // namespace panorama
