// src: RTTI (.?AVCBaseCombatWeapon@@ in server.dll); public Source SDK 2013 basecombatweapon_shared.cpp
//      CBaseCombatWeapon::IsViewModelVisible (server.dll:0x7c9a80, 292 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"

class CServerViewModelEnt : public CEntityInstance {
public:
    uint64_t m_aEffectsGap[(0x320 - sizeof(CEntityInstance)) / sizeof(uint64_t)];
    uint32_t m_fEffects; // +0x320
};
static_assert(offsetof(CServerViewModelEnt, m_fEffects) == 0x320, "m_fEffects");

class CServerPlayerVMView : public CBaseEntity {
public:
    bool CallIsPlayer() {
        typedef bool (*Fn)(CServerPlayerVMView*);
        return (*reinterpret_cast<Fn* const*>(this))[0x498 / 8](this);
    }

    uint64_t m_aViewModelGap[(0xf44 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    uint32_t m_nViewModelAlign;
    CBaseHandle m_hViewModel[3]; // +0xf44
};
static_assert(offsetof(CServerPlayerVMView, m_hViewModel) == 0xf44, "m_hViewModel");

class CServerOwnerProbeVM : public CBaseEntity {
public:
    CServerPlayerVMView* CallMyCombatCharacterPointer() {
        typedef CServerPlayerVMView* (*Fn)(CServerOwnerProbeVM*);
        return (*reinterpret_cast<Fn* const*>(this))[0x4e0 / 8](this);
    }
};

class CServerWeaponVMVisible : public CBaseEntity {
public:
    bool IsViewModelVisible() const; // server.dll:0x7c9a80 (292 B)

    uint64_t m_aWeaponHeader[(0x7a8 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    CBaseHandle m_hOwner;      // +0x7a8
    int32_t m_nViewModelIndex; // +0x7ac
};
static_assert(offsetof(CServerWeaponVMVisible, m_hOwner) == 0x7a8, "m_hOwner");
static_assert(offsetof(CServerWeaponVMVisible, m_nViewModelIndex) == 0x7ac, "m_nViewModelIndex");

bool CServerWeaponVMVisible::IsViewModelVisible() const {
    CBaseEntity* pRawOwner = GameEntityFromHandle(m_hOwner);
    CServerPlayerVMView* pOwner = pRawOwner
        ? static_cast<CServerOwnerProbeVM*>(pRawOwner)->CallMyCombatCharacterPointer()
        : nullptr;
    if (!pOwner || !pOwner->CallIsPlayer()) {
        return false;
    }
    CBaseEntity* pVM = EntityFromHandle(pOwner->m_hViewModel[m_nViewModelIndex]);
    if (!pVM) {
        return false;
    }
    return (reinterpret_cast<CServerViewModelEnt*>(pVM)->m_fEffects & 0x20u) == 0;
}
