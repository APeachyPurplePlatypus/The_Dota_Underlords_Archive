// src: RTTI .?AVCDAC_UI_UnitScenePanel@@ (vtable client.dll:0xd53120)
#include "source2/client_dac_ui_unit_scene_panel.h"
#include "source2/client_entity_handle_lookup.h"

// client.dll:0x2365b0 (314 B)
CDAC_UI_UnitScenePanel::~CDAC_UI_UnitScenePanel() {
    if (C_BaseEntity* pPreviewUnit = ClientEntityFromHandle(m_hPreviewUnit)) {
        UTIL_Remove(pPreviewUnit);
        m_hPreviewUnit = CBaseHandle();
    }
}
