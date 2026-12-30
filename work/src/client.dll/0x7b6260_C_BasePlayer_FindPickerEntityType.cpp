// src: RTTI (.?AVC_BasePlayer@@); sibling of FindPickerEntityClass (client.dll:0x7b5d70, public SDK game/server/player.cpp);
//      str "NULL entity in global entity list!\n"; vtable client.dll:0xe60fb0 slot 418 (+0xd10)
#include "source2/client_entity_index_lookup.h"
#include "source2/mathlib/vector_inlines.h"

__declspec(dllimport) void DevWarning(const char* pMsg, ...); // tier0

// src: client.dll:0xbf59e0 (CSchemaClassBinding inheritance test)
class CSchemaClassBinding {
public:
    bool IsA(const CSchemaClassBinding* pClassBinding) const;
};

static inline bool IsPointSized(C_BaseEntity* pEntity) {
    return !pEntity->GetCollisionProp() || pEntity->GetCollisionProp()->m_flRadius == 0.0f;
}

static inline C_BaseEntity* FindEntityTypeNearestFacing(const Vector& origin, const Vector& facing, float threshold,
                                                        const CSchemaClassBinding* pClassBinding) {
    float bestDot = threshold;
    C_BaseEntity* best_ent = nullptr;

    for (const CEntityIdentity* pInfo = g_pClientEntitySystem->m_EntityList.m_pFirstActiveEntity; pInfo; pInfo = pInfo->m_pNext) {
        C_BaseEntity* ent = reinterpret_cast<C_BaseEntity*>(pInfo->m_pInstance);
        if (!ent) {
            DevWarning("NULL entity in global entity list!\n");
            continue;
        }

        if (!ent->Schema_DynamicBinding()->IsA(pClassBinding))
            continue;

        if (IsPointSized(ent))
            continue;

        Vector to_ent = ent->m_pGameSceneNode->GetAbsOrigin() - origin;
        VectorNormalize(to_ent);
        float dot = DotProduct(facing, to_ent);
        if (dot <= bestDot)
            continue;

        bestDot = dot;
        best_ent = ent;
    }
    return best_ent;
}

// client.dll:0x7b6260 (445 B), slot 418
C_BaseEntity* C_BasePlayer::FindPickerEntityType(const CSchemaClassBinding* pClassBinding) {
    C_BaseEntity* pEntity = FindEntityTypeForward(pClassBinding);
    if (!pEntity) {
        Vector forward;
        ComputeEyeDirection(&forward, nullptr, nullptr);
        Vector origin = WorldSpaceCenterV();
        pEntity = FindEntityTypeNearestFacing(origin, forward, 0.95f, pClassBinding);
    }
    return pEntity;
}
