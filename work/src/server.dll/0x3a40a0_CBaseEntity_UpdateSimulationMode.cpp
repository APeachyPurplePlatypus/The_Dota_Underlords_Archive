// src: RTTI (CDevtestHierarchy / CBaseEntity simulation mode update, server.dll:0x3a40a0)
#include <stdint.h>

extern int32_t g_nPhysicsComponentSlot;

struct CPhysicsComponentState {
    uint8_t m_aStatePrefix[0x210];
    void* m_pPhysicsHandle; // +0x210
};

class CPhysicsComponentInner {
public:
    void** m_pVTable;

    CPhysicsComponentState* GetPhysicsState() {
        typedef CPhysicsComponentState* (*FnV48)(CPhysicsComponentInner*);
        return reinterpret_cast<FnV48>(m_pVTable[0x48 / 8])(this);
    }
};

struct CPhysicsComponentHolder {
    void* m_pHolderPrefix;
    CPhysicsComponentInner* m_pInner; // +0x08
};

struct CComponentClassMeta {
    uint8_t m_aMetaPrefix[0x58];
    const uint16_t* m_pSlotOffsets; // +0x58
};

struct CEntityComponentTable {
    void* m_pComponentStorage;       // +0x00
    CComponentClassMeta* m_pMeta;    // +0x08
};

struct CEntitySubNode {
    uint8_t m_aSubPrefix[0x40];
    void* m_pSubAttachment; // +0x40
};

struct CEntityHierarchyNode {
    uint8_t m_aNodePrefix[0x50];
    CEntitySubNode* m_pSubNode; // +0x50
};

struct CEntityModeBits {
    uint32_t m_nLowBits : 2;
    uint32_t m_bModeA : 1; // bit 2 (0x04)
    uint32_t m_bModeB : 1; // bit 3 (0x08)
    uint32_t m_bModeC : 1; // bit 4 (0x10)
    uint32_t m_nRestBits : 27;
};

struct CEntityFlags320 {
    uint32_t m_nLowBits : 5;
    uint32_t m_bFlag5 : 1;  // bit 5
    uint32_t m_nMidBits : 4;
    uint32_t m_bFlag10 : 1; // bit 10
    uint32_t m_nRestBits : 21;
};

struct CEntityFlags33C {
    uint32_t m_nLowBits : 7;
    uint32_t m_bFlag7 : 1;  // bit 7
    uint32_t m_nRestBits : 24;
};

class CBaseEntitySimMode {
public:
    void** m_pVTable;                    // +0x00
    void* m_pIdentityUnused;             // +0x08
    CEntityComponentTable* m_pCompTable; // +0x10
    uint8_t m_aPreModeFields[0x150];     // +0x18..+0x168
    uint32_t m_nModeFlags;               // +0x168
    uint8_t m_aMidFieldsA[0x34];         // +0x16c..+0x1a0
    CEntityHierarchyNode* m_pHierarchy;  // +0x1a0
    uint8_t m_aMidFieldsB[0x178];        // +0x1a8..+0x320
    uint32_t m_nFlags320;                // +0x320
    uint8_t m_aMidFieldsC[0x18];         // +0x324..+0x33c
    uint32_t m_nFlags33c;                // +0x33c

    bool ShouldUseModeA() {
        typedef bool (*FnV4B0)(CBaseEntitySimMode*);
        return reinterpret_cast<FnV4B0>(m_pVTable[0x4b0 / 8])(this);
    }

    CPhysicsComponentHolder* GetPhysicsHolder() {
        CEntityComponentTable* pTable = m_pCompTable;
        void* pStorage = pTable->m_pComponentStorage;
        if (pStorage) {
            uint16_t nOff = pTable->m_pMeta->m_pSlotOffsets[g_nPhysicsComponentSlot];
            if (nOff != 0xffffu) {
                return *reinterpret_cast<CPhysicsComponentHolder**>(
                    reinterpret_cast<uint8_t*>(pStorage) + nOff);
            }
        }
        return nullptr;
    }

    void UpdateSimulationMode();
};

void CBaseEntitySimMode::UpdateSimulationMode() {
    if (ShouldUseModeA()) {
        m_nModeFlags = (m_nModeFlags & ~0x18u) | 4u;
        return;
    }

    uint32_t nFlags = m_nFlags320;
    if ((bool)((nFlags >> 5) & 1u)) {
        CEntitySubNode* pSub = m_pHierarchy->m_pSubNode;
        if ((!pSub || !pSub->m_pSubAttachment) && !(bool)((nFlags >> 10) & 1u)) {
            m_nModeFlags = (m_nModeFlags & ~0x14u) | 8u;
            return;
        }
    }

    if (!(bool)((m_nFlags33c >> 7) & 1u)) {
        CPhysicsComponentHolder* pHolder = GetPhysicsHolder();
        CPhysicsComponentState* pState = pHolder->m_pInner->GetPhysicsState();
        if (!pState || !pState->m_pPhysicsHandle) {
            m_nModeFlags = (m_nModeFlags & ~0x14u) | 8u;
            return;
        }
    }

    m_nModeFlags = (m_nModeFlags & ~0x0cu) | 0x10u;
}
