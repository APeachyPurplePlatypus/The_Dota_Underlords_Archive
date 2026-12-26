// src: RTTI CPlayerInfo, secondary IPlayerInfo vtable slot 20.
// src: guess - GetModelName reads the skeleton's CModelState::m_ModelName.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_playerinfo.h"
#include "source2/entity_class_init.h"

extern int32_t g_nBodyComponentSlotIndex; // src: server.dll:0x11ee720

static CBodyComponentServer* FindBodyComponent(const CEntityIdentity* identity)
{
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

const char* CPlayerInfo::GetModelName()
{
    auto* body = FindBodyComponent(m_pParent->m_pEntity);
    auto* skeleton = static_cast<CSkeletonInstance*>(body->m_pSceneNode->GetSkeletonForAnim());
    if (skeleton && skeleton->m_modelState.m_ModelName.m_pString)
        return skeleton->m_modelState.m_ModelName.m_pString;
    return "";
}
