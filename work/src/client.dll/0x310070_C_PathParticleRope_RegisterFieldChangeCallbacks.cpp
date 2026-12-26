// src: str "pinStateChanged", "parametersChanged", "effectStateChanged", "CPathParticleRope"
#include "source2/client_path_particle_rope.h"
#include "source2/network_field_change_table.h"

// client.dll:0x310070 guess: name
void C_PathParticleRope_RegisterFieldChangeCallbacks(int nPhase) {
    if (nPhase == 1) {
        const NetworkFieldChangeCallback_t callbacks[] = {
            NETWORK_FIELD_CHANGE_CALLBACK(C_PathParticleRope, "CPathParticleRope", pinStateChanged, 3, 0),
            NETWORK_FIELD_CHANGE_CALLBACK(C_PathParticleRope, "CPathParticleRope", parametersChanged, 3, 0),
            NETWORK_FIELD_CHANGE_CALLBACK(C_PathParticleRope, "CPathParticleRope", effectStateChanged, 3, 0),
        };
        RegisterNetworkFieldChangeCallbacks(g_pNetworkMessages, callbacks);
    }
}
