// src: RTTI (.?AVCDAC_UI_UnitScenePanelInteract@@), header work/include/source2/client_dac_ui_unit_scene_panel.h;
//      client.dll:0x239670 (282 B).
// Reconstructed CDAC_UI_UnitScenePanelInteract::UpdateDragPosition.

#include <float.h>
#include "source2/client_dac_ui_unit_scene_panel.h"
#include "source2/panorama_fillcolor_p17.h" // CUILength

void CDAC_UI_UnitScenePanelInteract::UpdateDragPosition() {
    panorama::CUILength x = {FLT_MIN, 0};
    panorama::CUILength y = {FLT_MIN, 0};
    panorama::CUILength z = {FLT_MIN, 0};
    m_hDragPanel.Get()->GetPosition(&x, &y, &z, true);
    float flX = x.m_flValue;
    m_nLastDragX = static_cast<int32_t>(flX + m_hDragPanel.Get()->m_pPanel->GetActualRenderWidth() * 0.5f);
}
