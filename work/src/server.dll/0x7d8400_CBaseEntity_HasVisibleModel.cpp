// src: RTTI CBaseEntity, slot 108 (+0x360), inherited by CBaseModelEntity and CBaseAnimating.
// src: guess - HasVisibleModel tests EF_NODRAW and the skeleton's model handle.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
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

bool CBaseEntity::HasVisibleModel() const
{
    constexpr uint32_t EF_NODRAW = 1u << 5;
    if (IsEffectActive(EF_NODRAW))
        return false;

    auto* body = FindBodyComponent(m_pEntity);
    auto* skeleton = static_cast<CSkeletonInstance*>(body->m_pSceneNode->GetSkeletonForAnim());
    return skeleton && skeleton->m_modelState.m_hModel;
}
