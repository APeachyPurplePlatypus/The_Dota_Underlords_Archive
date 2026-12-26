// src: RTTI .?AVCBasePlayer@@ slot 138; Source SDK game/server/player.cpp CBasePlayer::MakeTracer.
#include "source2/server_entity_handle_lookup.h"

// server.dll:0x7ee2f0 (198 B)
void CBasePlayer::MakeTracer(const Vector& vecTracerSrc, const CGameTrace& tr, int iTracerType) {
    CBaseCombatWeapon* pActiveWeapon = GetActiveWeapon();
    if (pActiveWeapon) {
        pActiveWeapon->MakeTracer(vecTracerSrc, tr, iTracerType);
        return;
    }

    CBaseEntity::MakeTracer(vecTracerSrc, tr, iTracerType);
}
