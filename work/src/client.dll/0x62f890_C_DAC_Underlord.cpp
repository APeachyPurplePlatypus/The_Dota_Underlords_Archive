// src: RTTI (.?AVC_DAC_Underlord@@ in client.dll:0x62f990)
// Reconstructed C_DAC_Underlord methods: ClientThink.

#include "../../include/source2/client_dac_underlord.h"

void C_DAC_Underlord::ClientThink() {
    UpdateUnderlordVisuals();
    ProcessQueuedScene();
}
