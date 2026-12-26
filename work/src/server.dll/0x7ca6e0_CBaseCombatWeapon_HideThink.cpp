// src: RTTI .?AVCBaseCombatWeapon@@ slot 404; Source SDK game/shared/basecombatweapon_shared.cpp HideThink.
#include "source2/server_entity_handle_lookup.h"

// src: public Source SDK basecombatweapon_shared.cpp GetOwner
inline CBaseCombatCharacter* WeaponOwner(const CBaseCombatWeapon* pWeapon) {
    CBaseEntity* pOwner = EntitySystemInstance(EntitySystemHandle(pWeapon->m_hOwner));
    return pOwner ? pOwner->MyCombatCharacterPointer() : nullptr;
}

// server.dll:0x7ca6e0 (399 B)
void CBaseCombatWeapon::HideThink() {
    // Only hide if we're still the active weapon.
    if (WeaponOwner(this) && WeaponOwner(this)->GetActiveWeapon() == this)
        SetWeaponVisible(false);
}
