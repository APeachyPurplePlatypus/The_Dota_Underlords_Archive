// src: RTTI (.?AVC_InfoVisibilityBox@@ in client.dll:0x28bf80, 0x28c230)
// Reconstructed C_InfoVisibilityBox methods: UpdateOnRemove, OnPostAnimUpdate.

#include "../../include/source2/client_info_visibility_box.h"

void C_InfoVisibilityBox::UpdateOnRemove() {
    InfoVisBox_BaseEntityUpdateOnRemove(this);
    if (m_bEnabled) {
        m_bEnabled = false;
        UpdateVisibilityBox();
    }
}

void C_InfoVisibilityBox::OnPostAnimUpdate() {
    BasePostAnimUpdate();
    UpdateVisibilityBox();
}
