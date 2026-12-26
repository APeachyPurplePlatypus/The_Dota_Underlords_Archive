// src: str "animationLayerOpChanged", "animationLayerOrderChanged", "animationLayerCycleReset", "CAnimationLayer"
#include "source2/network_field_change_table.h"
#include "source2/predictioncopy.h"

// client.dll:0x2f8a40 (registered by the initializer client.dll:0x29270) guess: name
void CAnimationLayer_RegisterFieldChangeCallbacks(int nPhase) {
    if (nPhase == 1) {
        const NetworkFieldChangeCallback_t callbacks[] = {
            NETWORK_FIELD_CHANGE_CALLBACK(CAnimationLayer, "CAnimationLayer", animationLayerOpChanged, 0, 1),
            NETWORK_FIELD_CHANGE_CALLBACK(CAnimationLayer, "CAnimationLayer", animationLayerOrderChanged, 1, 1, C_BaseEntity*, const int32_t*),
            NETWORK_FIELD_CHANGE_CALLBACK(CAnimationLayer, "CAnimationLayer", animationLayerCycleReset, 3, 0),
        };
        RegisterNetworkFieldChangeCallbacks(g_pNetworkMessages, callbacks);
    }
}
