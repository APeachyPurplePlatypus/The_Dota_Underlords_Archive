// One line of physics_report_active
// src: server.dll:0x4006c0, client.dll:0x2c0fa0 (server: passed to the enumeration 0x4007d0 by 0x400c10 / 0x400c20), str '%s - %s %s\n';
//      public Source SDK 2013 game/server/physics.cpp CallbackReport (entity class and name; the class name stood in for a
//      missing name there, here it is the model name)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_playerinfo.h"
#include "source2/entity_class_init.h"
#include "source2/tier1/utlstring.h"

extern int32_t g_nBodyComponentSlotIndex; // src: server.dll:0x11ee720
extern int LOG_PHYSICS_SYS;               // src: server.dll:0x125a558

static CBodyComponentServer* FindBodyComponent(const CEntityIdentity* identity) {
    void* instance = identity->m_pInstance;
    if (instance) {
        auto* entityClass = static_cast<CEntityClass*>(identity->m_pClass);
        uint16_t offset = entityClass->m_ComponentOffsets[g_nBodyComponentSlotIndex].m_nOffset;
        if (offset != 0xffff) {
            CBodyComponentServer* body;
            memcpy(&body, static_cast<char*>(instance) + offset, sizeof(body));
            return body;
        }
    }
    return nullptr;
}

static const char* GetModelName(const CBaseEntity* pEntity) {
    auto* body = FindBodyComponent(pEntity->m_pEntity);
    auto* skeleton = static_cast<CSkeletonInstance*>(body->m_pSceneNode->GetSkeletonForAnim());
    if (skeleton && skeleton->m_modelState.m_ModelName.m_pString)
        return skeleton->m_modelState.m_ModelName.m_pString;
    return "";
}

static const char* GetClassname(const CBaseEntity* pEntity) {
    const char* pszClassname = pEntity->m_pEntity->m_designerName;
    return pszClassname ? pszClassname : "";
}

void CallbackReport(CBaseEntity* pEntity, const CUtlString& sExtraInfo) {
    const char* pszName = pEntity->m_pEntity->m_name ? pEntity->m_pEntity->m_name : "";
    if (!static_cast<int>(strlen(pszName))) {
        pszName = GetModelName(pEntity);
    }
    if (LoggingSystem_IsChannelEnabled(LOG_PHYSICS_SYS, LS_WARNING)) {
        LoggingSystem_Log(LOG_PHYSICS_SYS, LS_WARNING, "%s - %s %s\n", GetClassname(pEntity), pszName,
                          sExtraInfo.String());
    }
}
