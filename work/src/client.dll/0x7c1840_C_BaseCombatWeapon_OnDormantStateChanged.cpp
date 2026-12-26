// src: RTTI .?AVC_BaseCombatWeapon@@, vtable client.dll:0xe66738 slot 11; public SDK c_basecombatweapon.cpp
//      C_BaseCombatWeapon::NotifyShouldTransmit has the state machine
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

enum { ENTITY_NOT_DORMANT = 0 }; // guess: name
enum { WEAPON_IS_CARRIED_BY_PLAYER = 1, WEAPON_IS_ACTIVE = 2 }; // src: public SDK shareddefs.h

static inline C_BaseEntity* GetOwnerEntityOf(const C_BaseCombatWeapon* pWeapon) {
    return GameEntityFromHandle(pWeapon->m_hOwner);
}

// public SDK C_BaseCombatWeapon::GetOwner; slot 154 returns the combat character
static inline C_BaseCombatCharacter* GetOwner(const C_BaseCombatWeapon* pWeapon) {
    C_BaseEntity* pEntity = GetOwnerEntityOf(pWeapon);
    return pEntity ? reinterpret_cast<C_BaseCombatCharacter*>(pEntity->IsVisiblePointTarget()) : nullptr;
}

static inline void SetState(C_BaseCombatWeapon* pWeapon, int nState) {
    if (pWeapon->m_iState != nState)
        pWeapon->m_iState = nState;
}

// client.dll:0x7c1840 (448 B)
void C_BaseCombatWeapon::OnDormantStateChanged(int nOldState, int nNewState) {
    if (nNewState != ENTITY_NOT_DORMANT && !ShouldDrawBase())
        Holster(nullptr);
    C_BaseAnimating::OnDormantStateChanged(nOldState, nNewState);

    if (nNewState != ENTITY_NOT_DORMANT) {
        // The owner takes care of the weapon that comes back
        if (m_iState == WEAPON_IS_ACTIVE)
            m_iState = WEAPON_IS_CARRIED_BY_PLAYER;
    } else if (m_iState == WEAPON_IS_CARRIED_BY_PLAYER) {
        if (GetOwner(this) && GetOwner(this)->GetActiveWeapon() == this)
            SetState(this, WEAPON_IS_ACTIVE);
    }
}
