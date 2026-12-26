// src: RTTI (.?AVCStylePropertyBorderRadius@panorama@@, client.dll:0xb405d0, 181 B);
//      uses shared source2/panorama_style_border.h & source2/panorama/iuipanel.h.
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /fp:fast.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"
#include "source2/panorama/iuipanel.h"

namespace panorama {

class CStylePropertyBorderRadiusOps : public CStylePropertyBorderRadius {
public:
    void Interpolate(IUIPanel* pPanel, const CStyleProperty* pOtherBase, float flProgress); // src: guess - interpolates 4 corner X/Y lengths (client.dll:0xb405d0, 181 B)
};

// client.dll:0xb405d0 (181 B)
void CStylePropertyBorderRadiusOps::Interpolate(IUIPanel* pPanel, const CStyleProperty* pOtherBase, float flProgress) {
    const CStylePropertyBorderRadius* pOther = static_cast<const CStylePropertyBorderRadius*>(pOtherBase);
    for (int i = 0; i < 4; ++i) {
        m_Corners[i].m_Horizontal = CStyleLength::Interpolate(
            flProgress,
            m_Corners[i].m_Horizontal,
            pOther->m_Corners[i].m_Horizontal,
            pPanel->GetActualRenderWidth());
        m_Corners[i].m_Vertical = CStyleLength::Interpolate(
            flProgress,
            m_Corners[i].m_Vertical,
            pOther->m_Corners[i].m_Vertical,
            pPanel->GetActualRenderHeight());
    }
}

} // namespace panorama
