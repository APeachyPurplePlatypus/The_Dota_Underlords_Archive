// src: RTTI (.?AVCBaseCombatWeapon@@ in server.dll:0x7c8eb0, 188 B).
//      Uses frozen work/src/server.dll/include/w174_dac_entity_lookup.h and source2/networkvar.h read-only.
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "include/w174_dac_entity_lookup.h"
#include "source2/networkvar.h"

class CServerWeaponOwnerActive : public CBaseEntity {
public:
    uint64_t m_aCharacterPrefix[(0x958 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    CBaseHandle m_hActiveWeapon; // +0x958
};
static_assert(offsetof(CServerWeaponOwnerActive, m_hActiveWeapon) == 0x958, "m_hActiveWeapon");

class CServerWeaponStateUpdate : public CBaseEntity {
public:
    typedef CServerWeaponStateUpdate ThisClass;

    int32_t SyncStateWithOwner(const CServerWeaponOwnerActive* pOwner); // server.dll:0x7c8eb0 (188 B)

    void NetworkStateChanged(uint32_t nFieldOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex) {
        typedef void (*Fn)(CServerWeaponStateUpdate*, uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);
        (*reinterpret_cast<Fn* const*>(this))[0xa0 / 8](this, nFieldOffset, nArrayIndex, nPathIndex);
    }

    uint64_t m_aWeaponPrefix[(0x7d0 - sizeof(CBaseEntity)) / sizeof(uint64_t)];
    CNetworkVar(int32_t, m_iState); // +0x7d0
};
static_assert(offsetof(CServerWeaponStateUpdate, m_iState) == 0x7d0, "m_iState");

int32_t CServerWeaponStateUpdate::SyncStateWithOwner(const CServerWeaponOwnerActive* pOwner) {
    int32_t nTargetState = (GameEntityFromHandle(pOwner->m_hActiveWeapon) == this) ? 2 : 1;
    m_iState = nTargetState;
    return 1;
}
