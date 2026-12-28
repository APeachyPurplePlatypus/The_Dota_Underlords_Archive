// src: RTTI CBaseCombatWeapon, slot 9 (CBaseAnimating::Activate), server.dll:0x7c5f50
#include "source2/server_entity_handle_lookup.h"

void CBaseCombatWeapon::Activate(int nActivateType) {
    CBaseAnimating::Activate(nActivateType);

    if (!m_pWeaponInfo)
        LoadWeaponData();

    if (!GetOwnerEntity() && !g_pGameRules->IsAllowedToSpawn(this))
        Server_RemoveEntity(g_pGameEntitySystem, this);
}
