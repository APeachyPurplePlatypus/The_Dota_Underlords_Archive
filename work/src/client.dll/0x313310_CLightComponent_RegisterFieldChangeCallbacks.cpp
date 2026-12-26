// src: str "LightRangeChanged", "LightRenderingChanged", "LightShapeChanged", "MixedShadowsChanged", "CLightComponent"
#include "source2/client_light_entity.h"
#include "source2/network_field_change_table.h"

// client.dll:0x313310 guess: name
void CLightComponent_RegisterFieldChangeCallbacks(int nPhase) {
    if (nPhase == 1) {
        const NetworkFieldChangeCallback_t callbacks[] = {
            NETWORK_FIELD_CHANGE_CALLBACK(CLightComponent, "CLightComponent", LightRangeChanged, 1, 0, C_BaseEntity*, const float*),
            NETWORK_FIELD_CHANGE_CALLBACK(CLightComponent, "CLightComponent", LightRenderingChanged, 3, 0),
            NETWORK_FIELD_CHANGE_CALLBACK(CLightComponent, "CLightComponent", LightShapeChanged, 3, 0),
            NETWORK_FIELD_CHANGE_CALLBACK(CLightComponent, "CLightComponent", MixedShadowsChanged, 3, 0),
        };
        RegisterNetworkFieldChangeCallbacks(g_pNetworkMessages, callbacks);
    }
}
