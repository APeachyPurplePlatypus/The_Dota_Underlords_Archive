// src: str "skeletonModelChanged", "skeletonMeshGroupMaskChanged", "skeletonMotionTypeChanged", "CModelState"
#include "source2/client_entities.h"
#include "source2/network_field_change_table.h"

// client.dll:0x311480 guess: name
void CModelState_RegisterFieldChangeCallbacks(int nPhase) {
    if (nPhase == 1) {
        const NetworkFieldChangeCallback_t callbacks[] = {
            NETWORK_FIELD_CHANGE_CALLBACK(CModelState, "CModelState", skeletonModelChanged, 1, 0, C_BaseEntity*, const void*),
            NETWORK_FIELD_CHANGE_CALLBACK(CModelState, "CModelState", skeletonMeshGroupMaskChanged, 1, 1, C_BaseEntity*, const uint64_t*),
            NETWORK_FIELD_CHANGE_CALLBACK(CModelState, "CModelState", skeletonMotionTypeChanged, 3, 0),
        };
        RegisterNetworkFieldChangeCallbacks(g_pNetworkMessages, callbacks);
    }
}
