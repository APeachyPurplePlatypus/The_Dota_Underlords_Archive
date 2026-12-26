// src: RTTI .?AVCDCGGameMovement@@ slot 57 = CGameMovement::GetWaterCheckPosition (client.dll:0x85dc00,
//      server.dll:0x857d80; 286 B each). Body: public Source SDK game/shared/gamemovement.cpp.
// Server build of work/src/client.dll/0x85dc00_CGameMovement_GetWaterCheckPosition.cpp (same text, server entity classes).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/server_gamemovement.h"

void CGameMovement::GetWaterCheckPosition(int waterLevel, Vector* pos)
{
    (*pos)[0] = mv->GetAbsOrigin()[0] + (GetPlayerMins()[0] + GetPlayerMaxs()[0]) * 0.5;
    (*pos)[1] = mv->GetAbsOrigin()[1] + (GetPlayerMins()[1] + GetPlayerMaxs()[1]) * 0.5;

    switch (waterLevel) {
    case WL_Eyes:
        (*pos)[2] = mv->GetAbsOrigin()[2] + player->GetViewOffset()[2];
        return;

    case WL_Waist:
        (*pos)[2] = mv->GetAbsOrigin()[2] + (GetPlayerMins()[2] + GetPlayerMaxs()[2]) * 0.5;
        return;

    default:
        (*pos)[2] = mv->GetAbsOrigin()[2] + GetPlayerMins()[2] + 1;
    }
}
