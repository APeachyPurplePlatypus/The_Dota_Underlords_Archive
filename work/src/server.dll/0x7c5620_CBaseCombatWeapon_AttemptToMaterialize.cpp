// src: RTTI (??_7CBaseCombatWeapon@@6B@ in server.dll:0x7c5620, 147 B);
//      public Source SDK 2013 game/server/basecombatweapon.cpp CBaseCombatWeapon::AttemptToMaterialize.
#include "source2/server_entities.h"

// server.dll:0x7c5620 (147 B)
void CBaseCombatWeapon::AttemptToMaterialize() {
    float flTime = g_pGameRules->FlWeaponTryRespawn(this);
    if (flTime == 0.0f) {
        Materialize();
        return;
    }
    SetNextThink((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + flTime, nullptr);
}
