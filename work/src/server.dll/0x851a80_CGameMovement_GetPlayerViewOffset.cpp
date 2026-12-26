// src: RTTI .?AVCDCGGameMovement@@ slot 10 = CGameMovement::GetPlayerViewOffset (client.dll:0x857990,
//      server.dll:0x851a80; 345 B each). The public SDK body is `return ducked ? VEC_DUCK_VIEW : VEC_VIEW;`; this
//      build returns the player's own view offset with the game-rules height: two function-local static Vectors
//      (two guards without an initialiser body: the Vector default constructor is user-provided and empty).
// Server build of work/src/client.dll/0x857990_CGameMovement_GetPlayerViewOffset.cpp (same text, server entity classes).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/server_gamemovement.h"

const Vector& CGameMovement::GetPlayerViewOffset(bool ducked) const
{
    static Vector vecDuckedOffset; // guess: names
    static Vector vecStandingOffset;

    if (ducked) {
        vecDuckedOffset = player->GetViewOffset();
        vecDuckedOffset.z = VEC_DUCK_VIEW.z;
        return vecDuckedOffset;
    } else {
        vecStandingOffset = player->GetViewOffset();
        vecStandingOffset.z = VEC_VIEW.z;
        return vecStandingOffset;
    }
}
