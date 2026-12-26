// src: RTTI (.?AVCBaseCombatWeapon@@ in server.dll); public Source SDK 2013 basecombatweapon_shared.cpp
//      CBaseCombatWeapon::ShouldDisplayReloadHUDHint (server.dll:0x7c8550, 358 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h and source2/ammo_def.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"
#include "../../include/source2/ammo_def.h"

class CServerCombatCharacterView : public CBaseEntity {
public:
    bool CallIsPlayer() {
        typedef bool (*Fn)(CServerCombatCharacterView*);
        return (*reinterpret_cast<Fn* const*>(this))[0x498 / 8](this);
    }

    uint64_t m_aCharState[(0x8bc - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    uint32_t m_nCharAlign;
    int32_t m_iAmmo[32]; // +0x8bc
};
static_assert(offsetof(CServerCombatCharacterView, m_iAmmo) == 0x8bc, "m_iAmmo offset");

class CServerWeaponOwnerProbe : public CBaseEntity {
public:
    CServerCombatCharacterView* CallMyCombatCharacterPointer() {
        typedef CServerCombatCharacterView* (*Fn)(CServerWeaponOwnerProbe*);
        return (*reinterpret_cast<Fn* const*>(this))[0x4e0 / 8](this);
    }
};

static inline int GetAmmoCount_ServerReloadHint(const CServerCombatCharacterView* pCharacter, int iAmmoIndex) {
    if (iAmmoIndex == -1) {
        return 0;
    }
    if (GetAmmoDef()->MaxCarry(iAmmoIndex) == INFINITE_AMMO) {
        return 999;
    }
    return pCharacter->m_iAmmo[iAmmoIndex];
}

class CServerBaseCombatWeaponView : public CBaseEntity {
public:
    int CallGetMaxClip1() {
        typedef int (*Fn)(CServerBaseCombatWeaponView*);
        return (*reinterpret_cast<Fn* const*>(this))[0xae0 / 8](this);
    }
    bool CallUsesClipsForAmmo1() {
        typedef bool (*Fn)(CServerBaseCombatWeaponView*);
        return (*reinterpret_cast<Fn* const*>(this))[0xb50 / 8](this);
    }

    bool ShouldDisplayReloadHUDHint(); // server.dll:0x7c8550 (358 B)

    uint64_t m_aWeaponHeader[(0x7a8 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    CBaseHandle m_hOwner;          // +0x7a8
    uint32_t m_aWeaponMid[10];
    int32_t m_iPrimaryAmmoType;    // +0x7d4
    int32_t m_iSecondaryAmmoType;  // +0x7d8
    int32_t m_iClip1;              // +0x7dc
    uint32_t m_aWeaponRest[29];
    int32_t m_iReloadHudHintCount; // +0x854
};
static_assert(offsetof(CServerBaseCombatWeaponView, m_hOwner) == 0x7a8, "m_hOwner");
static_assert(offsetof(CServerBaseCombatWeaponView, m_iPrimaryAmmoType) == 0x7d4, "m_iPrimaryAmmoType");
static_assert(offsetof(CServerBaseCombatWeaponView, m_iClip1) == 0x7dc, "m_iClip1");
static_assert(offsetof(CServerBaseCombatWeaponView, m_iReloadHudHintCount) == 0x854, "m_iReloadHudHintCount");

bool CServerBaseCombatWeaponView::ShouldDisplayReloadHUDHint() {
    if (m_iReloadHudHintCount >= 1) {
        return false;
    }
    CBaseEntity* pRawOwner = GameEntityFromHandle(m_hOwner);
    CServerCombatCharacterView* pOwner = pRawOwner
        ? static_cast<CServerWeaponOwnerProbe*>(pRawOwner)->CallMyCombatCharacterPointer()
        : nullptr;
    if (!pOwner) {
        return false;
    }
    if (!pOwner->CallIsPlayer()) {
        return false;
    }
    if (!CallUsesClipsForAmmo1()) {
        return false;
    }
    if (m_iClip1 >= (CallGetMaxClip1() / 2)) {
        return false;
    }
    if (GetAmmoCount_ServerReloadHint(pOwner, m_iPrimaryAmmoType) > 0) {
        return true;
    }
    return false;
}
