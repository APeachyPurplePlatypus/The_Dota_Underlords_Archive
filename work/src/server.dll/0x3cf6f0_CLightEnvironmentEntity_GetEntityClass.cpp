// src: str "light_environment" / "CLightEnvironmentEntity" / "An environment light entity", base
//      "light_directional" / "CLightDirectionalEntity" / "A directional light entity"
//      (server.dll 0x3cf6f0, 709 B; same body as client.dll 0x28e780): CLightEnvironmentEntity entity class getter.
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, /d2OptimizeMagicStatics- /fp:fast).

#include "source2/entity_class_init.h"

namespace EntityClassInit {

EntClassInfo_t* GetEntityClassInfo_CLightEntity(); // src: server.dll:0x3ce430 (str "light_omni")
ScriptClassDesc_t* GetScriptDesc_CBaseModelEntity(); // src: server.dll:0x42eef0 (str "CBaseModelEntity", "Base entity with model")

extern datamap_t g_CLightDirectionalEntity_DataMap;  // src: server.dll:0x1157080
extern datamap_t g_CLightDirectionalEntity_PredMap;  // src: server.dll:0x1159378
extern datamap_t g_CLightEnvironmentEntity_DataMap;  // src: server.dll:0x11570f0
extern datamap_t g_CLightEnvironmentEntity_PredMap;  // src: server.dll:0x1159340
extern CEntityClass* g_pCache_GetEntityClass_CLightEnvironmentEntity; // src: server.dll:0x1253950

struct CLightEntityClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() { return GetEntityClassInfo_CLightEntity(); }
};

struct CLightDirectionalEntityClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CLightEntityClassInfo> s_info(
            "light_directional", "CLightDirectionalEntity", "A directional light entity",
            &g_CLightDirectionalEntity_DataMap, &g_CLightDirectionalEntity_PredMap);
        return &s_info;
    }
};

CEntityClass* GetEntityClass_CLightEnvironmentEntity() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CLightEnvironmentEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CLightDirectionalEntityClassInfo> s_info(
            "light_environment", "CLightEnvironmentEntity", "An environment light entity",
            &g_CLightEnvironmentEntity_DataMap, &g_CLightEnvironmentEntity_PredMap);
        g_pCache_GetEntityClass_CLightEnvironmentEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetScriptDesc_CBaseModelEntity();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}

} // namespace EntityClassInit
