// src: schema (CBodyComponent slot table, CBaseEntity::m_pEntity +0x10), server.dll:0x435050 (87 B)
#include <cstdint>

extern int32_t g_nBodyComponentIndex_435050; // 0x11ee720

struct CModelHandle_435050 {
    uint8_t m_aPrefix[0x3b4];
    int32_t m_nField3b4;
};

struct CSceneNode_435050 {
    void** m_pVTable;

    CModelHandle_435050* GetModelData() {
        typedef CModelHandle_435050* (*Fn)(CSceneNode_435050*);
        return reinterpret_cast<Fn>(m_pVTable[0x48 / 8])(this);
    }
};

struct CBodyComponent_435050 {
    void* m_pVTable;
    CSceneNode_435050* m_pSceneNode;
};

struct CComponentClassMeta_435050 {
    uint8_t m_aHead[0x58];
    uint16_t* m_pSlotOffsets;
};

struct CComponentStorage_435050 {
    uint8_t* m_pBase;
    CComponentClassMeta_435050* m_pMeta;
};

struct CEntityWithBody_435050 {
    uint8_t m_aHead[0x10];
    CComponentStorage_435050* m_pComponents;

    int32_t GetBodyField3b4();
};

int32_t CEntityWithBody_435050::GetBodyField3b4() {
    CComponentStorage_435050* pStorage = m_pComponents;
    uint8_t* pBase = pStorage->m_pBase;
    if (!pBase) {
        return 0;
    }
    uint16_t nOffset = pStorage->m_pMeta->m_pSlotOffsets[g_nBodyComponentIndex_435050];
    if (nOffset == 0xffffu) {
        return 0;
    }
    CBodyComponent_435050* pComp = *reinterpret_cast<CBodyComponent_435050**>(pBase + nOffset);
    if (!pComp) {
        return 0;
    }
    CModelHandle_435050* pModel = pComp->m_pSceneNode->GetModelData();
    if (!pModel) {
        return 0;
    }
    return pModel->m_nField3b4;
}
