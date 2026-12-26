// src: RTTI (CTriggerPlayerMovement, server.dll:0x981c70)
#define GAME_DLL
#include "source2/networkvar.h"

class CPlayerLocalMovementData {
public:
    typedef CPlayerLocalMovementData ThisClass;

    virtual ~CPlayerLocalMovementData();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t pathIndex);

    uint8_t m_aLocalFields[0xa0]; // +0x08..+0xa8
    CNetworkVar(bool, m_bAllowAutoMovement); // +0xa8
};
static_assert(offsetof(CPlayerLocalMovementData, m_bAllowAutoMovement) == 0xa8, "m_bAllowAutoMovement");

class CTriggerTargetEntity {
public:
    void** m_pVTable;                    // +0x00
    uint8_t m_aEntityPrefix[0xa38];      // +0x08..+0xa40
    CPlayerLocalMovementData m_Local;    // +0xa40 (+0xae8 = m_bAllowAutoMovement)
    uint8_t m_aPostLocalFields[0x258];   // +0xaf0..+0xd48
    uint64_t m_nButtonMaskB;             // +0xd48
    uint64_t m_nButtonMaskA;             // +0xd50

    bool IsPlayer() {
        typedef bool (*FnV498)(CTriggerTargetEntity*);
        return reinterpret_cast<FnV498>(m_pVTable[0x498 / 8])(this);
    }
};
static_assert(offsetof(CTriggerTargetEntity, m_Local) == 0xa40, "m_Local");
static_assert(offsetof(CTriggerTargetEntity, m_nButtonMaskB) == 0xd48, "m_nButtonMaskB");
static_assert(offsetof(CTriggerTargetEntity, m_nButtonMaskA) == 0xd50, "m_nButtonMaskA");

class CTriggerPlayerMovement {
public:
    void** m_pVTable;                 // +0x00
    uint8_t m_aTriggerFields[0x24c];  // +0x08..+0x254
    uint32_t m_spawnflags;            // +0x254

    bool PassesTriggerFilters(CTriggerTargetEntity* pOther) {
        typedef bool (*FnV700)(CTriggerPlayerMovement*, CTriggerTargetEntity*);
        return reinterpret_cast<FnV700>(m_pVTable[0x700 / 8])(this, pOther);
    }

    void StartTouch(CTriggerTargetEntity* pOther);
};

void CTriggerPlayerMovement::StartTouch(CTriggerTargetEntity* pOther) {
    if (!PassesTriggerFilters(pOther))
        return;
    if (!pOther || !pOther->IsPlayer())
        return;

    if ((bool)((m_spawnflags >> 0xb) & 1u)) {
        pOther->m_nButtonMaskA |= 4ULL;
    }
    if ((bool)((m_spawnflags >> 0xc) & 1u)) {
        pOther->m_nButtonMaskA |= 0x10000ULL;
    }
    if ((bool)((m_spawnflags >> 0xd) & 1u)) {
        pOther->m_nButtonMaskB |= 2ULL;
    }
    if ((bool)((m_spawnflags >> 7) & 1u)) {
        pOther->m_Local.m_bAllowAutoMovement = false;
    }
}
