// src: RTTI (.?AVCDragZoom@panorama@@; client.dll:0xba9d90, 281 B);
//      str "DragZoomFastTransition", "DragZoomSlowTransition";
//      uses canonical source2/panorama/iuipanel.h, panel2d.h.
// guess: member and helper names.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

class CDragZoom : public CPanel2D {
public:
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // src: client.dll:0xba9d90 (281 B)
    void SetPan(float flX, float flY);                                       // src: client.dll:0xba8e00

    uint64_t m_nUnk20;        // +0x20
    float m_flPanX;           // +0x28
    float m_flPanY;           // +0x2c
    bool m_bFitToWindow;      // +0x30
    float m_flZoom;           // +0x34
    uint64_t m_nUnk38;        // +0x38
    CPanel2D* m_pContent;     // +0x40
    uint32_t m_nUnk48;        // +0x48
    float m_flScaledHeight;   // +0x4c
    float m_flScaledWidth;    // +0x50
    float m_flActualHeight;   // +0x54
    float m_flActualWidth;    // +0x58
    float m_flMinZoom;        // +0x5c
    uint32_t m_nUnk60;        // +0x60
    bool m_bResetPending;     // +0x64
    float m_flContentScale;   // +0x68
    uint32_t m_nUnk6c;        // +0x6c
    uint32_t m_nUnk70;        // +0x70
    uint32_t m_nUnk74;        // +0x74
    uint32_t m_nUnk78;        // +0x78
    bool m_bZoomFill;         // +0x7c
};
static_assert(offsetof(CDragZoom, m_pContent) == 0x40, "CDragZoom::m_pContent");
static_assert(offsetof(CDragZoom, m_flContentScale) == 0x68, "CDragZoom::m_flContentScale");
static_assert(offsetof(CDragZoom, m_bZoomFill) == 0x7c, "CDragZoom::m_bZoomFill");

void CDragZoom::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);
    m_flActualHeight = m_pPanel->GetActualLayoutHeight();
    m_flActualWidth = m_pPanel->GetActualLayoutWidth();
    m_flScaledHeight = m_pContent->m_pPanel->GetContentHeight() * m_flContentScale;
    m_flScaledWidth = m_pContent->m_pPanel->GetContentWidth() * m_flContentScale;

    float flRatioY = m_flActualHeight / m_flScaledHeight;
    float flRatioX = m_flActualWidth / m_flScaledWidth;
    if (!m_bZoomFill) {
        m_flMinZoom = (flRatioY < flRatioX) ? flRatioY : flRatioX;
    } else {
        m_flMinZoom = (flRatioY > flRatioX) ? flRatioY : flRatioX;
    }

    if (m_bResetPending) {
        m_pContent->m_pPanel->AddClass("DragZoomSlowTransition");
        m_pContent->m_pPanel->RemoveClass("DragZoomFastTransition");
        m_pContent->m_pPanel->ApplyStyles(true);

        if (m_bFitToWindow) {
            m_flPanX = 0.0f;
            m_flPanY = 0.0f;
            m_flZoom = m_flMinZoom;
        } else {
            m_flZoom = 1.0f;
        }
        SetPan(0.0f, 0.0f);
        m_bResetPending = false;
    }
}

} // namespace panorama
