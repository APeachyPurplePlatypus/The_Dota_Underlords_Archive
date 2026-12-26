#pragma once
// gpGlobals->curtime of the public Source SDK as the server code expands it: zero without globals, and the time is
// computed first when it is read outside the simulation (server.dll:0x850cea, 0x8e66ed).
#include "source2/server_entities.h"

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}
