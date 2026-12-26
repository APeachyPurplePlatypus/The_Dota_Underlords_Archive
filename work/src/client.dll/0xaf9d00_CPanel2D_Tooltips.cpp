// src: RTTI (.?AVCPanel2D@panorama@@, .?AVCLabel@panorama@@, .?AVCAnimatedImageStrip@panorama@@,
//      .?AVCDAC_UI_SettingsCheckbox@@ in client.dll)
// Reconstructed Source 2 panorama::CPanel2D & Clone() methods (5 RVAs in client.dll):
//   CPanel2D::GetContentPosition (0xaf9d00, 87 B), CPanel2D::BAllChildrenCanClone (0xafb5b0, 158 B),
//   CLabel::Clone (0xb0a550, 147 B), CAnimatedImageStrip::Clone (0xb071f0, 147 B),
//   CDAC_UI_SettingsCheckbox::Clone (0xb00300, 147 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

extern uint16_t g_nPanelDefaultTypeSym; // src: client.dll:0x104b988

// client.dll:0xaf9d00 (87 B)
void CPanel2D::GetContentPosition(const void* pRel, float* pOutX, float* pOutY) {
    PanelVec3_t pos = {0.0f, 0.0f, 0.0f};
    TransformPoint(pRel, pos, pos, 1);
    *pOutX = pos.x;
    *pOutY = pos.y;
}

// client.dll:0xafb5b0 (158 B)
bool CPanel2D::BAllChildrenCanClone() {
    uint16_t nExpected = g_nPanelDefaultTypeSym;
    if (GetPanelType().m_nId != nExpected) {
        return false;
    }
    for (int32_t i = 0; i < m_pPanel->GetChildCount(); ++i) {
        IUIPanel* pChildUI = m_pPanel->GetChild(i);
        CPanel2D* pChild = pChildUI ? static_cast<CPanel2D*>(pChildUI->ClientPtr()) : nullptr;
        if (!pChild->IsClonable()) {
            return false;
        }
    }
    return true;
}

// client.dll:0xb0a550 (147 B)
CLabel* CLabel::Clone() {
    if (!IsClonable()) {
        return nullptr;
    }
    CLabel* pCopy = new CLabel(GetParentClient(), nullptr);
    InitClonedPanel(pCopy);
    return pCopy;
}

// client.dll:0xb071f0 (147 B)
CImagePanel* CImagePanel::Clone() {
    if (!IsClonable()) {
        return nullptr;
    }
    CImagePanel* pCopy = new CImagePanel(GetParentClient(), nullptr);
    InitClonedPanel(pCopy);
    return pCopy;
}

} // namespace panorama

// client.dll:0xb00300 (147 B)
CDAC_UI_SettingsCheckbox* CDAC_UI_SettingsCheckbox::Clone() {
    if (!IsClonable()) {
        return nullptr;
    }
    CDAC_UI_SettingsCheckbox* pCopy = new CDAC_UI_SettingsCheckbox(GetParentClient(), nullptr);
    InitClonedPanel(pCopy);
    return pCopy;
}
