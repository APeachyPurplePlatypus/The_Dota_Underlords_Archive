// src: RTTI (.?AVCDAC_UI_UnitScenePanelInteract@@ in client.dll:0x239160)
// Reconstructed CDAC_UI_UnitScenePanelInteract::~CDAC_UI_UnitScenePanelInteract.

#include "../../include/source2/client_dac_ui_unit_scene_panel.h"

// client.dll:0x239160
CDAC_UI_UnitScenePanelInteract::~CDAC_UI_UnitScenePanelInteract() {
    if (m_hDragPanel.Get()) {
        m_hDragPanel.Get()->DeleteAsync(0.0f);
    }
}
