// src: RTTI .?AVC_InfoVisibilityBox@@ (client.dll vtable 0xd6a7d8, slot 7)
// Reconstructed Source 2 client C_InfoVisibilityBox method:
//   OnSpawn (0x28be90, 228 B; guess: name, as CViewAngleAnimation::OnSpawn).

#include "../../include/source2/client_info_visibility_box.h"

// client.dll:0x28be90 (228 B)
void C_InfoVisibilityBox::OnSpawn(CEntityKeyValues* pKV) {
    const uint32_t nStartDisabledKey = 0xa587193cu; // string token of "StartDisabled"

    InfoVisBox_EntityInstanceSpawn(this, pKV);
    Spawn(pKV);
    if (IsEntityInterpolating()) {
        bool bEnabled = !GetEntityKeyValueBool(pKV, nStartDisabledKey, false);
        if (bEnabled != m_bEnabled) {
            m_bEnabled = bEnabled;
            UpdateVisibilityBox();
        }
    }
}
