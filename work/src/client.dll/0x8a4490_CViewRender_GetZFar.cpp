// src: RTTI .?AVCViewRender@@ (client.dll vtable 0xe436a0, slot 21); Source SDK view.cpp
//   CViewRender::GetZFar (0x8a4490, 205 B)
#define SOURCE2_NO_GLOBAL_NEW
#define _USE_MATH_DEFINES
#include <math.h>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_viewrender.h"
#include "../../include/source2/tier1/convar.h"

extern ConVar r_farz;       // src: client.dll:0x117a4e0 (str "r_farz")
extern ConVar r_mapextents; // src: client.dll:0x117a170 (str "r_mapextents")
extern C_BasePlayer* g_pLocalPlayer; // src: client.dll:0x11622d8 (as in client_base_entity_ops.h)

// client.dll:0x8a4490 (205 B)
float CViewRender::GetZFar() {
    if (r_farz.GetFloat() >= 1) {
        return r_farz.GetFloat();
    }
    // Use the far Z from the map's parameters.
    float farZ = r_mapextents.GetFloat() * M_PI_2;
    C_BasePlayer* pPlayer = g_pLocalPlayer;
    if (pPlayer) {
        if (pPlayer->GetFogParams() && pPlayer->GetFogParams()->farz > 0) {
            farZ = pPlayer->GetFogParams()->farz;
        }
        if (pPlayer->GetZFarOverride() > 0) {
            return pPlayer->GetZFarOverride();
        }
    }
    return farZ;
}
