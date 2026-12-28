// src: RTTI (.?AVC_PointClientUIWorldTextPanel@@ in client.dll:0x082390)
// Reconstructed C_PointClientUIWorldTextPanel::OnDataChanged.

#include "../../include/source2/client_point_world_text_panel.h"

void C_PointClientUIWorldTextPanel::OnDataChanged(int32_t updateType) {
    (void)updateType;
    BaseModelOnPostData();
    v225();
    RegisterRenderCallback();
    DisableClientThink();
    v228();
    ApplyMessageText(m_messageText);
}
