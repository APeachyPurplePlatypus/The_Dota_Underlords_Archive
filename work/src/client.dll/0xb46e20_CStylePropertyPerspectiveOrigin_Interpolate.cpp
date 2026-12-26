// src: RTTI (.?AVCStylePropertyPerspectiveOrigin@panorama@@, client.dll:0xb46e20..0xb470c8, 680 B across 3 CHAININFO chunks);
//      uses shared source2/panorama_style_border.h & source2/panorama/iuipanel.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"
#include "source2/panorama/iuipanel.h"

namespace panorama {

class CStylePropertyPerspectiveOrigin : public CStyleProperty {
public:
    void Interpolate(IUIPanel* pPanel, const CStyleProperty* pOtherBase, float flProgress); // src: guess - interpolates perspective-origin x/y values (client.dll:0xb46e20)

    bool m_bIsParentRelative; // +0x10
    CStyleLength m_X;         // +0x14
    CStyleLength m_Y;         // +0x1c
};
static_assert(sizeof(CStylePropertyPerspectiveOrigin) == 0x28, "CStylePropertyPerspectiveOrigin size");

// client.dll:0xb46e20 (171 B) + 0xb46ecb (492 B) + 0xb470b7 (17 B) = 680 B
void CStylePropertyPerspectiveOrigin::Interpolate(IUIPanel* pPanel, const CStyleProperty* pOtherBase, float flProgress) {
    if (pOtherBase->m_eSym.m_nId != m_eSym.m_nId) {
        return;
    }
    const CStylePropertyPerspectiveOrigin* pOther = static_cast<const CStylePropertyPerspectiveOrigin*>(pOtherBase);
    if (m_bIsParentRelative == pOther->m_bIsParentRelative) {
        m_X = CStyleLength::Interpolate(flProgress, m_X, pOther->m_X, pPanel->GetActualRenderWidth());
        m_Y = CStyleLength::Interpolate(flProgress, m_Y, pOther->m_Y, pPanel->GetActualRenderHeight());
        return;
    }
    CStyleLength x1 = m_X;
    CStyleLength y1 = m_Y;
    float flW1 = pPanel->GetActualRenderWidth();
    float flX1 = (x1.m_eUnits == 1) ? (x1.m_flValue / flW1) * 100.0f : x1.m_flValue;
    float flH1 = pPanel->GetActualRenderHeight();
    float flY1 = (y1.m_eUnits == 1) ? (y1.m_flValue / flH1) * 100.0f : y1.m_flValue;
    if (flX1 > 49.99f && flX1 < 50.01f && flY1 > 49.99f && flY1 < 50.01f) {
        m_bIsParentRelative = pOther->m_bIsParentRelative;
        m_X = CStyleLength::Interpolate(flProgress, m_X, pOther->m_X, pPanel->GetActualRenderWidth());
        m_Y = CStyleLength::Interpolate(flProgress, m_Y, pOther->m_Y, pPanel->GetActualRenderHeight());
        return;
    }
    CStyleLength x2 = pOther->m_X;
    CStyleLength y2 = pOther->m_Y;
    float flW2 = pPanel->GetActualRenderWidth();
    float flX2 = (x2.m_eUnits == 1) ? (x2.m_flValue / flW2) * 100.0f : x2.m_flValue;
    float flH2 = pPanel->GetActualRenderHeight();
    float flY2 = (y2.m_eUnits == 1) ? (y2.m_flValue / flH2) * 100.0f : y2.m_flValue;
    if (flX2 > 49.99f && flX2 < 50.01f && flY2 > 49.99f && flY2 < 50.01f) {
        m_X = CStyleLength::Interpolate(flProgress, m_X, pOther->m_X, pPanel->GetActualRenderWidth());
        m_Y = CStyleLength::Interpolate(flProgress, m_Y, pOther->m_Y, pPanel->GetActualRenderHeight());
        return;
    }
    m_X = pOther->m_X;
    m_Y = pOther->m_Y;
    m_bIsParentRelative = pOther->m_bIsParentRelative;
}

} // namespace panorama
