// src: RTTI (.?AVCBaseCombatWeapon@@ in server.dll); public Source SDK 2013 basecombatweapon_shared.cpp
//      CBaseCombatWeapon::HasSecondaryAmmo (server.dll:0x7c9790, 280 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h and source2/ammo_def.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"
#include "../../include/source2/ammo_def.h"

class CServerAmmoCharViewSec : public CBaseEntity {
public:
    uint64_t m_aCharState[(0x8bc - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    uint32_t m_nCharAlign;
    int32_t m_iAmmo[32]; // +0x8bc
};
static_assert(offsetof(CServerAmmoCharViewSec, m_iAmmo) == 0x8bc, "m_iAmmo");

class CServerOwnerProbeSec : public CBaseEntity {
public:
    CServerAmmoCharViewSec* CallMyCombatCharacterPointer() {
        typedef CServerAmmoCharViewSec* (*Fn)(CServerOwnerProbeSec*);
        return (*reinterpret_cast<Fn* const*>(this))[0x4e0 / 8](this);
    }
};

static inline int GetAmmoCount_Secondary(const CServerAmmoCharViewSec* pChar, int iAmmoIndex) {
    if (iAmmoIndex == -1) {
        return 0;
    }
    if (GetAmmoDef()->MaxCarry(iAmmoIndex) == INFINITE_AMMO) {
        return 999;
    }
    return pChar->m_iAmmo[iAmmoIndex];
}

class CServerWeaponHasSecondaryAmmo : public CBaseEntity {
public:
    bool CallUsesClipsForAmmo2() {
        typedef bool (*Fn)(CServerWeaponHasSecondaryAmmo*);
        return (*reinterpret_cast<Fn* const*>(this))[0xb58 / 8](this);
    }

    bool HasSecondaryAmmo(); // server.dll:0x7c9790 (280 B)

    uint64_t m_aWeaponHeader[(0x7a8 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    CBaseHandle m_hOwner;         // +0x7a8
    uint32_t m_aWeaponMid[11];
    int32_t m_iSecondaryAmmoType; // +0x7d8
    int32_t m_iClip1;             // +0x7dc
    int32_t m_iClip2;             // +0x7e0
};
static_assert(offsetof(CServerWeaponHasSecondaryAmmo, m_hOwner) == 0x7a8, "m_hOwner");
static_assert(offsetof(CServerWeaponHasSecondaryAmmo, m_iSecondaryAmmoType) == 0x7d8, "m_iSecondaryAmmoType");
static_assert(offsetof(CServerWeaponHasSecondaryAmmo, m_iClip2) == 0x7e0, "m_iClip2");

bool CServerWeaponHasSecondaryAmmo::HasSecondaryAmmo() {
    if (CallUsesClipsForAmmo2() && m_iClip2 > 0) {
        return true;
    }
    CBaseEntity* pRawOwner = GameEntityFromHandle(m_hOwner);
    CServerAmmoCharViewSec* pOwner = pRawOwner
        ? static_cast<CServerOwnerProbeSec*>(pRawOwner)->CallMyCombatCharacterPointer()
        : nullptr;
    if (!pOwner) {
        return false;
    }
    if (GetAmmoCount_Secondary(pOwner, m_iSecondaryAmmoType) <= 0) {
        return false;
    }
    return true;
}
