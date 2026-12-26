// src: RTTI (.?AVCDAC_UI_UnitScenePanelInteract@@), header work/include/source2/client_dac_ui_unit_scene_panel.h;
//      client.dll:0x239670 (282 B).
// Reconstructed CDAC_UI_UnitScenePanelInteract::UpdateDragPosition.

#include <float.h>
#include "source2/client_dac_ui_unit_scene_panel.h"

namespace panorama {
class CUILength {
public:
    CUILength() : m_flValue(FLT_MIN), m_eType(0) {}
    float m_flValue;
    int32_t m_eType;
};
} // namespace panorama

void CDAC_UI_UnitScenePanelInteract::UpdateDragPosition() {
    panorama::CUILength x;
    panorama::CUILength y;
    panorama::CUILength z;
    m_hDragPanel.Get()->ForwardStyleApply(x, y, z, true);
    float flX = x.m_flValue;
    m_nLastDragX = static_cast<int32_t>(flX + m_hDragPanel.Get()->m_pPanel->GetActualRenderWidth() * 0.5f);
}
