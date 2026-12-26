#pragma once
// Inline members of the server combat weapon and combat character that go through handles or the ammo table.
// src: public Source SDK basecombatweapon_shared.cpp, basecombatcharacter.cpp, player.h, util_shared.h.
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_think.h"
#include "source2/server_curtime.h"
#include "source2/ammo_def.h" // after server_entities.h, which defines ConVar

inline CBaseCombatCharacter* ToBaseCombatCharacter(CBaseEntity* pEntity) {
    if (!pEntity)
        return nullptr;
    return pEntity->MyCombatCharacterPointer();
}

inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<CBasePlayer*>(pEntity);
}

inline CBaseCombatCharacter* CBaseCombatWeapon::GetOwner() const {
    return ToBaseCombatCharacter(EntitySystemInstance(EntitySystemHandle(m_hOwner)));
}

inline int CBaseCombatCharacter::GetAmmoCount(int iAmmoIndex) const {
    if (iAmmoIndex == -1)
        return 0;
    // Infinite ammo?
    if (GetAmmoDef()->MaxCarry(iAmmoIndex) == INFINITE_AMMO)
        return 999;
    return m_iAmmo[iAmmoIndex];
}
