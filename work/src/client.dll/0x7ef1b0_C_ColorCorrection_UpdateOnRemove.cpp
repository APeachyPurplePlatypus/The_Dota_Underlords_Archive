// src: RTTI (.?AVC_ColorCorrection@@ in client.dll, vtable 0xe72788 slot 10: client.dll:0x7ef1b0);
//      public Source SDK 2013 game/client/c_colorcorrection.cpp C_ColorCorrection::UpdateOnRemove;
//      g_pColorCorrectionMgr (client.dll:0x111bc80), g_ColorCorrections (0x115c208), g_pClientMode (0x1162128).
// Reconstructed C_ColorCorrection::UpdateOnRemove (client.dll:0x7ef1b0, 165 B).

#include "source2/client_color_correction.h"
#include "source2/client_color_correction_volume.h"
#include "source2/clientmode_shared.h"

extern IClientMode* g_pClientModes[]; // src: client.dll:0x1162128 (one split screen slot)

// client.dll:0x7ef1b0 (165 B)
void C_ColorCorrection::UpdateOnRemove() {
    if (m_CCHandle && g_pColorCorrectionMgr) {
        g_pColorCorrectionMgr->RemoveColorCorrection(m_CCHandle);
    }

    g_ColorCorrections.FindAndFastRemove(this);

    for (int nSlot = 0; nSlot < 1; ++nSlot) {
        if (g_pClientModes[nSlot]) {
            g_pClientModes[nSlot]->OnColorCorrectionRemoved(this);
        }
    }

    C_BaseEntity::UpdateOnRemove();
}
