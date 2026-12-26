// src: RTTI .?AVCBaseCombatWeapon@@ slot 240; public Source SDK basecombatweapon_shared.cpp HandleAnimEvent.
#include "source2/server_combat_weapon.h"

// server.dll:0x7c4f10 (197 B)
void CBaseCombatWeapon::HandleAnimEvent(animevent_t* pEvent) {
    // If the player is receiving this message, pass it through
    CBasePlayer* pOwner = ToBasePlayer(GetOwner());
    if (pOwner)
        Operator_HandleAnimEvent(pEvent, pOwner);
}
