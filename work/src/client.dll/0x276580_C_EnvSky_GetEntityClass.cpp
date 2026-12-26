// src: str "env_sky" / "C_EnvSky" / "Draws the 2D skybox", base "basemodelentity" / "C_BaseModelEntity"
//      (client.dll 0x276580, 702 B): C_EnvSky entity class getter.
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, /d2OptimizeMagicStatics- /fp:fast).

#include "source2/entity_class_init.h"

namespace EntityClassInit {

EntClassInfo_t* GetEntityClassInfo_C_BaseEntity(); // src: client.dll:0x090ac0 (str "C_BaseEntity")
ScriptClassDesc_t* GetScriptDesc_C_BaseModelEntity(); // src: client.dll:0x2fb400 (str "C_BaseModelEntity", "Base entity with model")

extern datamap_t g_C_BaseModelEntity_DataMap; // src: client.dll:0x106a1c0
extern datamap_t g_C_BaseModelEntity_PredMap; // src: client.dll:0x107d240
extern datamap_t g_C_EnvSky_DataMap;          // src: client.dll:0x105a2e0
extern datamap_t g_C_EnvSky_PredMap;          // src: client.dll:0x1056a78
extern CEntityClass* g_pCache_GetEntityClass_C_EnvSky; // src: client.dll:0x114a1c8

struct C_BaseEntityClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() { return GetEntityClassInfo_C_BaseEntity(); }
};

struct C_BaseModelEntityClassInfo {
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<C_BaseEntityClassInfo> s_info(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_C_BaseModelEntity_DataMap,
            &g_C_BaseModelEntity_PredMap);
        return &s_info;
    }
};

CEntityClass* GetEntityClass_C_EnvSky() {
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_EnvSky;
    if (!pCached) {
        static CEntClassInfoInitT<C_BaseModelEntityClassInfo> s_info(
            "env_sky", "C_EnvSky", "Draws the 2D skybox", &g_C_EnvSky_DataMap, &g_C_EnvSky_PredMap);
        g_pCache_GetEntityClass_C_EnvSky = &s_class;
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
