// src: RTTI + schema (`work/schemas/server.dll.json`, `work/schemas/client.dll.json`);
//      Reconstructed Source 2 2-level abstract entity GetEntityClassInfo() getters (3-chunk 304 B).
// Canonical recipe: area=game (`14.29.30037`, `--profile valve`, `/d2OptimizeMagicStatics-`).

#include <stddef.h>
#include <stdint.h>

struct datamap_t;
struct CEntityClass;

namespace EntityClassInfoAbstract {

struct EntClassInfo_t {
    const char* m_pszDesignerName;    // +0x00
    const char* m_pszClassName;       // +0x08
    const char* m_pszDescription;     // +0x10
    CEntityClass* m_pEntityClass;     // +0x18
    EntClassInfo_t* m_pBaseClassInfo; // +0x20
    datamap_t* m_pDataDescMap;        // +0x28
    datamap_t* m_pPredDescMap;        // +0x30
};
static_assert(offsetof(EntClassInfo_t, m_pEntityClass) == 0x18, "m_pEntityClass offset");
static_assert(offsetof(EntClassInfo_t, m_pBaseClassInfo) == 0x20, "m_pBaseClassInfo offset");
static_assert(sizeof(EntClassInfo_t) == 0x38, "EntClassInfo_t size");

template <typename BaseClass>
struct CEntClassInfoInitT : EntClassInfo_t {
    CEntClassInfoInitT(
        const char* pszDesignerName,
        const char* pszClassName,
        const char* pszDescription,
        datamap_t* pDataMap,
        datamap_t* pPredMap) {
        m_pEntityClass = nullptr;
        m_pszDesignerName = pszDesignerName;
        m_pszClassName = pszClassName;
        m_pszDescription = pszDescription;
        m_pBaseClassInfo = BaseClass::GetEntityClassInfo();
        m_pDataDescMap = pDataMap;
        m_pPredDescMap = pPredMap;
    }
};

struct CExternalBaseClass {
    static EntClassInfo_t* GetEntityClassInfo();
};

extern datamap_t g_DataMapDerived;
extern datamap_t g_PredMapDerived;
extern datamap_t g_DataMapBase;
extern datamap_t g_PredMapBase;

struct CBase_C_BreakableProp { // src: client.dll:0x2fbba0 base "CBaseProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBaseClass> s_BaseInfo(
            nullptr, "CBaseProp", "CBaseProp", &g_DataMapBase, &g_PredMapBase);
        return &s_BaseInfo;
    }
};
EntClassInfo_t* GetEntityClassInfo_C_BreakableProp() { // src: client.dll:0x2fbba0 derived "C_BreakableProp"
    static CEntClassInfoInitT<CBase_C_BreakableProp> s_ClassInfo(
        nullptr, "C_BreakableProp", "C_BreakableProp", &g_DataMapDerived, &g_PredMapDerived);
    return &s_ClassInfo;
}
struct CBase_CBasePlayer { // src: server.dll:0x0c6ec0 base "CBaseCombatCharacter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBaseClass> s_BaseInfo(
            nullptr, "CBaseCombatCharacter", "CBaseCombatCharacter", &g_DataMapBase, &g_PredMapBase);
        return &s_BaseInfo;
    }
};
EntClassInfo_t* GetEntityClassInfo_CBasePlayer() { // src: server.dll:0x0c6ec0 derived "CBasePlayer"
    static CEntClassInfoInitT<CBase_CBasePlayer> s_ClassInfo(
        nullptr, "CBasePlayer", "CBasePlayer", &g_DataMapDerived, &g_PredMapDerived);
    return &s_ClassInfo;
}
struct CBase_CLogicalEntity { // src: server.dll:0x3d5cb0 base "CServerOnlyEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBaseClass> s_BaseInfo(
            nullptr, "CServerOnlyEntity", "CServerOnlyEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_BaseInfo;
    }
};
EntClassInfo_t* GetEntityClassInfo_CLogicalEntity() { // src: server.dll:0x3d5cb0 derived "CLogicalEntity"
    static CEntClassInfoInitT<CBase_CLogicalEntity> s_ClassInfo(
        nullptr, "CLogicalEntity", "CLogicalEntity", &g_DataMapDerived, &g_PredMapDerived);
    return &s_ClassInfo;
}
struct CBase_CBreakableProp { // src: server.dll:0x431070 base "CBaseProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBaseClass> s_BaseInfo(
            nullptr, "CBaseProp", "CBaseProp", &g_DataMapBase, &g_PredMapBase);
        return &s_BaseInfo;
    }
};
EntClassInfo_t* GetEntityClassInfo_CBreakableProp() { // src: server.dll:0x431070 derived "CBreakableProp"
    static CEntClassInfoInitT<CBase_CBreakableProp> s_ClassInfo(
        nullptr, "CBreakableProp", "CBreakableProp", &g_DataMapDerived, &g_PredMapDerived);
    return &s_ClassInfo;
}
struct CBase_CServerOnlyPointEntity { // src: server.dll:0x4357d0 base "CServerOnlyEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBaseClass> s_BaseInfo(
            nullptr, "CServerOnlyEntity", "CServerOnlyEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_BaseInfo;
    }
};
EntClassInfo_t* GetEntityClassInfo_CServerOnlyPointEntity() { // src: server.dll:0x4357d0 derived "CServerOnlyPointEntity"
    static CEntClassInfoInitT<CBase_CServerOnlyPointEntity> s_ClassInfo(
        nullptr, "CServerOnlyPointEntity", "CServerOnlyPointEntity", &g_DataMapDerived, &g_PredMapDerived);
    return &s_ClassInfo;
}
struct CBase_CFlexExpresserShim { // src: server.dll:0x44dcf0 base "CFlexCycler"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBaseClass> s_BaseInfo(
            nullptr, "CFlexCycler", "CFlexCycler", &g_DataMapBase, &g_PredMapBase);
        return &s_BaseInfo;
    }
};
EntClassInfo_t* GetEntityClassInfo_CFlexExpresserShim() { // src: server.dll:0x44dcf0 derived "CFlexExpresserShim"
    static CEntClassInfoInitT<CBase_CFlexExpresserShim> s_ClassInfo(
        nullptr, "CFlexExpresserShim", "CFlexExpresserShim", &g_DataMapDerived, &g_PredMapDerived);
    return &s_ClassInfo;
}
struct CBase_CPhysForce { // src: server.dll:0x89e7c0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBaseClass> s_BaseInfo(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_BaseInfo;
    }
};
EntClassInfo_t* GetEntityClassInfo_CPhysForce() { // src: server.dll:0x89e7c0 derived "CPhysForce"
    static CEntClassInfoInitT<CBase_CPhysForce> s_ClassInfo(
        nullptr, "CPhysForce", "CPhysForce", &g_DataMapDerived, &g_PredMapDerived);
    return &s_ClassInfo;
}

} // namespace EntityClassInfoAbstract
