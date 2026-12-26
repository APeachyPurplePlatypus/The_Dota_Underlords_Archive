// src: RTTI (.?AVCBaseCombatWeapon@@ in server.dll:0x7c4a00, 166 B);
//      public Source SDK 2013 basecombatweapon_shared.cpp CBaseCombatWeapon::UpdateTransmitState.
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"

class CServerOwnerCombatProbe : public CBaseEntity {
public:
    void* CallMyCombatCharacterPointer() {
        typedef void* (*Fn)(CServerOwnerCombatProbe*);
        return (*reinterpret_cast<Fn* const*>(this))[0x4e0 / 8](this);
    }
};

class CServerWeaponTransmitBase : public CEntityInstance {
public:
    int32_t UpdateTransmitState(); // server.dll:0x3a40a0

    uint64_t m_aBasePrefix[(0x168 - sizeof(CEntityInstance)) / sizeof(uint64_t)];
    uint32_t m_nTransmitFlags; // +0x168
};
static_assert(offsetof(CServerWeaponTransmitBase, m_nTransmitFlags) == 0x168, "m_nTransmitFlags");

class CServerWeaponTransmit : public CServerWeaponTransmitBase {
public:
    int32_t UpdateWeaponTransmitState(); // server.dll:0x7c4a00 (166 B)

    uint64_t m_aWeaponBody[(0x7a8 - sizeof(CServerWeaponTransmitBase)) / sizeof(uint64_t)];
    CBaseHandle m_hOwner; // +0x7a8
};
static_assert(offsetof(CServerWeaponTransmit, m_hOwner) == 0x7a8, "m_hOwner");

int32_t CServerWeaponTransmit::UpdateWeaponTransmitState() {
    CBaseEntity* pOwner = GameEntityFromHandle(m_hOwner);
    if (pOwner && static_cast<CServerOwnerCombatProbe*>(pOwner)->CallMyCombatCharacterPointer()) {
        uint32_t nFlags = (m_nTransmitFlags & ~0x0Cu) | 0x10u;
        m_nTransmitFlags = nFlags;
        return static_cast<int32_t>(nFlags);
    }
    return CServerWeaponTransmitBase::UpdateTransmitState();
}
