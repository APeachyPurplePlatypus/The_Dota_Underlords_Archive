// src: RTTI (CDevtestHierarchyChild), str ("%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n"), server.dll:0x708b40 (162 B)
#include <cstdint>

extern "C" __declspec(dllimport) void Warning(const char* pszFmt, ...);
extern void BaseSpawn_6f2ea0(void* pSelf);
extern int32_t g_nBodyComponentSlot_708b40;

struct CModelInfo_708b40 {
    uint8_t m_aPrefix[0x218];
    const char* m_pszModelName;
};

struct CBodyOwner_708b40 {
    void** m_pVTable;

    CModelInfo_708b40* GetModelInfo() {
        typedef CModelInfo_708b40* (*Fn)(CBodyOwner_708b40*);
        return reinterpret_cast<Fn>(m_pVTable[0x48 / 8])(this);
    }
};

struct CBodyComp_708b40 {
    void* m_pSelf;
    CBodyOwner_708b40* m_pOwner;
};

struct CClassDesc_708b40 {
    uint8_t m_aPrefix[0x58];
    uint16_t* m_pCompOffsets;
};

struct CEntityIdentity_708b40 {
    uint8_t* m_pBase;
    CClassDesc_708b40* m_pDesc;
    uint8_t m_aMid[0x10];
    const char* m_pszClassName;
};

struct CDevtestHierarchyChild {
    uint8_t m_aHead[0x10];
    CEntityIdentity_708b40* m_pEntity;
    uint8_t m_aMid[0x200 - 0x18];
    int32_t m_nHealth;
    int32_t m_nMaxHealth;
    uint8_t m_nLifeState;
    uint8_t m_nTakeDamageFlag;

    CBodyComp_708b40* FindBodyComponent() const {
        CEntityIdentity_708b40* pId = m_pEntity;
        uint8_t* pBase = pId->m_pBase;
        if (pBase) {
            uint16_t uOff = pId->m_pDesc->m_pCompOffsets[g_nBodyComponentSlot_708b40];
            if (uOff != 0xffff) {
                return *reinterpret_cast<CBodyComp_708b40**>(pBase + uOff);
            }
        }
        return nullptr;
    }

    void Spawn();
};

void CDevtestHierarchyChild::Spawn() {
    BaseSpawn_6f2ea0(this);
    if (m_nTakeDamageFlag != 0 || m_nHealth == 0) {
        return;
    }
    CModelInfo_708b40* pModel = FindBodyComponent()->m_pOwner->GetModelInfo();
    const char* pszModel = (pModel && pModel->m_pszModelName) ? pModel->m_pszModelName : "";
    const char* pszClass = m_pEntity->m_pszClassName ? m_pEntity->m_pszClassName : "";
    Warning("%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n",
        pszClass, pszModel);
}
