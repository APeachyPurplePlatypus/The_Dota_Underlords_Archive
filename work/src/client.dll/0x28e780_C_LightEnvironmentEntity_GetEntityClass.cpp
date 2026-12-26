// src: str "light_environment" / "C_LightEnvironmentEntity" / "An environment light entity", base
//      "light_directional" / "C_LightDirectionalEntity" / "A directional light entity"
//      (client.dll 0x28e780, 709 B): C_LightEnvironmentEntity entity class getter.
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, /d2OptimizeMagicStatics- /fp:fast).

#include "source2/entity_class_init.h"

namespace EntityClassInit {

EntClassInfo_t* GetEntityClassInfo_C_LightEntity(); // src: client.dll:0x28dab0 (str "light_omni")
ScriptClassDesc_t* GetScriptDesc_C_BaseModelEntity(); // src: client.dll:0x2fb400 (str "C_BaseModelEntity", "Base entity with model")

extern datamap_t g_C_LightDirectionalEntity_DataMap;  // src: client.dll:0x105a890
extern datamap_t g_C_LightDirectionalEntity_PredMap;  // src: client.dll:0x105c3e8
extern datamap_t g_C_LightEnvironmentEntity_DataMap;  // src: client.dll:0x105a9e0
extern datamap_t g_C_LightEnvironmentEntity_PredMap;  // src: client.dll:0x105c420
extern CEntityClass* g_pCache_GetEntityClass_C_LightEnvironmentEntity; // src: client.dll:0x114b038

struct C_LightEntityClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() { return GetEntityClassInfo_C_LightEntity(); }
};

struct C_LightDirectionalEntityClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<C_LightEntityClassInfo> s_info(
            "light_directional", "C_LightDirectionalEntity", "A directional light entity",
            &g_C_LightDirectionalEntity_DataMap, &g_C_LightDirectionalEntity_PredMap);
        return &s_info;
    }
};

CEntityClass* GetEntityClass_C_LightEnvironmentEntity() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_LightEnvironmentEntity;
    if (!pCached) {
        static CEntClassInfoInitT<C_LightDirectionalEntityClassInfo> s_info(
            "light_environment", "C_LightEnvironmentEntity", "An environment light entity",
            &g_C_LightEnvironmentEntity_DataMap, &g_C_LightEnvironmentEntity_PredMap);
        g_pCache_GetEntityClass_C_LightEnvironmentEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetScriptDesc_C_BaseModelEntity();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}

} // namespace EntityClassInit
