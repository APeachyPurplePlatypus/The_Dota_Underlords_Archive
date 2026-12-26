// src: RTTI .?AVCDAC_UI_ScenePanel@@ (client.dll:0x1ef4f0 is slot 7 of its vtable 0xd42f68 and of the derived ones)

#include "../../include/source2/client_dac_ui_underlord_scene_panel.h"

void CDAC_UI_ScenePanel::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);
    m_bLayoutTraversed = true;
}
