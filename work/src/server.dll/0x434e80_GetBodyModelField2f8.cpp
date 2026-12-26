// src: schema (CBodyComponent slot table, CBaseEntity::m_pEntity +0x10), server.dll:0x434e80 (88 B)
#include <cstdint>

extern int32_t g_nBodyComponentIndex_434e80; // 0x11ee720

struct CModelHandle_434e80 {
    uint8_t m_aPrefix[0x2f8];
    void* m_pData2f8;
};

struct CSceneNode_434e80 {
    void** m_pVTable;

    CModelHandle_434e80* GetModelData() {
        typedef CModelHandle_434e80* (*Fn)(CSceneNode_434e80*);
        return reinterpret_cast<Fn>(m_pVTable[0x48 / 8])(this);
    }
};

struct CBodyComponent_434e80 {
    void* m_pVTable;
    CSceneNode_434e80* m_pSceneNode;
};

struct CComponentClassMeta_434e80 {
    uint8_t m_aHead[0x58];
    uint16_t* m_pSlotOffsets;
};

struct CComponentStorage_434e80 {
    uint8_t* m_pBase;
    CComponentClassMeta_434e80* m_pMeta;
};

struct CEntityWithBody_434e80 {
    uint8_t m_aHead[0x10];
    CComponentStorage_434e80* m_pComponents;

    void* GetBodyField2f8();
};

void* CEntityWithBody_434e80::GetBodyField2f8() {
    CComponentStorage_434e80* pStorage = m_pComponents;
    uint8_t* pBase = pStorage->m_pBase;
    if (!pBase) {
        return nullptr;
    }
    uint16_t nOffset = pStorage->m_pMeta->m_pSlotOffsets[g_nBodyComponentIndex_434e80];
    if (nOffset == 0xffffu) {
        return nullptr;
    }
    CBodyComponent_434e80* pComp = *reinterpret_cast<CBodyComponent_434e80**>(pBase + nOffset);
    if (!pComp) {
        return nullptr;
    }
    CModelHandle_434e80* pModel = pComp->m_pSceneNode->GetModelData();
    if (!pModel) {
        return nullptr;
    }
    return pModel->m_pData2f8;
}
