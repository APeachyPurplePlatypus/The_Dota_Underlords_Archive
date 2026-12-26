// src: RTTI .?AVCDCGGameMovement@@ slot 74 = CGameMovement::SetDuckedEyeOffset (server.dll:0x85add0).
//      Body: public Source SDK game/shared/gamemovement.cpp; client twin client.dll:0x860440.
#include "include/gamemovement_netvars.h"

void CGameMovement::SetDuckedEyeOffset(float duckFraction) {
    if (!player->IsAlive()) {
        return;
    }
    Vector vDuckHullMin = GetPlayerMins(true);
    Vector vStandHullMin = GetPlayerMins(false);
    float flMore = vDuckHullMin.z - vStandHullMin.z;

    Vector vDuckViewOffset = GetPlayerViewOffset(true);
    Vector vStandViewOffset = GetPlayerViewOffset(false);
    Vector vNewOffset = player->GetViewOffset();
    vNewOffset.z = ((vDuckViewOffset.z - flMore) * duckFraction) + (vStandViewOffset.z * (1.0f - duckFraction));
    player->SetViewOffset(vNewOffset);
}
