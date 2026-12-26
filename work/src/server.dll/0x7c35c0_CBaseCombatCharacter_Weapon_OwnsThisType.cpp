// src: RTTI .?AVCBasePlayer@@ slot 319; Source SDK game/server/basecombatcharacter.cpp Weapon_OwnsThisType.
#include "source2/server_entity_handle_lookup.h"

bool EntityIdentityNameMatches(CEntityIdentity* pIdentity, const char* pszClassName); // src: server.dll:0xb152f0 (public Source SDK CBaseEntity::ClassMatches)

inline CBaseCombatWeapon* MyWeapon(const CBaseCombatCharacter* pCharacter, int i) {
    return static_cast<CBaseCombatWeapon*>(EntityInstanceFromHandle(g_pEntityList, pCharacter->m_hMyWeapons[i]));
}

// server.dll:0x7c35c0 (378 B)
CBaseCombatWeapon* CBaseCombatCharacter::Weapon_OwnsThisType(const char* pszWeapon, int iSubType) {
    for (int i = 0; i < m_hMyWeapons.Count(); i++) {
        CBaseCombatWeapon* pWeapon = MyWeapon(this, i);
        if (pWeapon && EntityIdentityNameMatches(pWeapon->m_pEntity, pszWeapon)) {
            if (MyWeapon(this, i)->GetSubType() == iSubType)
                return MyWeapon(this, i);
        }
    }
    return nullptr;
}
