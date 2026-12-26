// src: RTTI (.?AVCStylePropertyClip@panorama@@, client.dll:0xb4a3e0, 391 B);
//      uses shared source2/panorama_style_border.h & source2/panorama/iuipanel.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"
#include "source2/panorama/iuipanel.h"

namespace panorama {

class CStylePropertyClip : public CStyleProperty {
public:
    void Interpolate(IUIPanel* pPanel, const CStyleProperty* pOtherBase, float flProgress); // src: guess - interpolates clip rect/radial values (client.dll:0xb4a3e0, 391 B)

    bool m_bHasRect;            // +0x10
    CStyleLength m_RectTop;     // +0x14
    CStyleLength m_RectRight;   // +0x1c
    CStyleLength m_RectBottom;  // +0x24
    CStyleLength m_RectLeft;    // +0x2c
    bool m_bHasRadial;          // +0x34
    CStyleLength m_CenterX;     // +0x38
    CStyleLength m_CenterY;     // +0x40
    float m_flStartAngle;       // +0x48
    float m_flSweepAngle;       // +0x4c
};
static_assert(sizeof(CStylePropertyClip) == 0x50, "CStylePropertyClip size");

// client.dll:0xb4a3e0 (391 B)
void CStylePropertyClip::Interpolate(IUIPanel* pPanel, const CStyleProperty* pOtherBase, float flProgress) {
    if (pOtherBase->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    const CStylePropertyClip* pOther = static_cast<const CStylePropertyClip*>(pOtherBase);
    m_RectTop = CStyleLength::Interpolate(flProgress, m_RectTop, pOther->m_RectTop, pPanel->GetActualRenderWidth());
    m_RectRight = CStyleLength::Interpolate(flProgress, m_RectRight, pOther->m_RectRight, pPanel->GetActualRenderHeight());
    m_RectBottom = CStyleLength::Interpolate(flProgress, m_RectBottom, pOther->m_RectBottom, pPanel->GetActualRenderWidth());
    m_RectLeft = CStyleLength::Interpolate(flProgress, m_RectLeft, pOther->m_RectLeft, pPanel->GetActualRenderHeight());
    m_CenterX = CStyleLength::Interpolate(flProgress, m_CenterX, pOther->m_CenterX, pPanel->GetActualRenderWidth());
    m_CenterY = CStyleLength::Interpolate(flProgress, m_CenterY, pOther->m_CenterY, pPanel->GetActualRenderHeight());
    m_flStartAngle = (pOther->m_flStartAngle - m_flStartAngle) * flProgress + m_flStartAngle;
    m_flSweepAngle = (pOther->m_flSweepAngle - m_flSweepAngle) * flProgress + m_flSweepAngle;
}

} // namespace panorama
