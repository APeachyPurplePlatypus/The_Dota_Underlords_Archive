// src: RTTI .?AVC_BaseVRHandAttachment@@ vtable client.dll:0xe67608 slot 274; schema C_PropVRHand::m_LiteralHandType
#include "source2/client_collision_attribute_change.h"
#include "source2/client_vr_hand_model_override.h"
#include "source2/entity_handle_parts.h"
#include "source2/entity_handle_set.h"
#include "source2/gameentitysystem.h"
#include "source2/saverestore_ops_p20.h"

// guess: names, from the hand that sets them
enum : uint64_t {
    INTERACTION_LAYER_RIGHT_HAND = 0x800000,
    INTERACTION_LAYER_LEFT_HAND = 0x1000000,
    INTERACTION_LAYER_HAND_ATTACHMENT = 0x2000000,
    INTERACTION_LAYER_HELD_BY_HAND = 0x400000,
};
enum { LITERAL_HAND_LEFT = 0, LITERAL_HAND_RIGHT = 1 };

// guess: name; the token of the attribute that holds the HMD avatar of the hand
enum : uint32_t { ATTRIBUTE_HMD_AVATAR = 0x1859d24 };

// src: client.dll:0x71ae70 hangs the node below another one, or takes it out of the hierarchy; guess: name.
void SceneNode_SetParent(CGameSceneNode* pNode, CGameSceneNode* pParent, CUtlStringToken nAttachName, const matrix3x4_t* pOffset);

static inline CAttributeDict* AttributesOf(CEntityInstance* pEntity) {
    CAttrDictEntityOwner* pOwner = reinterpret_cast<CAttrDictEntityOwner*>(pEntity->m_pEntity);
    if (!pOwner->m_pAttrDict)
        pOwner->m_pAttrDict = new CAttributeDict();
    return pOwner->m_pAttrDict;
}

static inline uint64_t HandLayer(int nHand) {
    switch (nHand) {
    case LITERAL_HAND_LEFT: return INTERACTION_LAYER_LEFT_HAND;
    case LITERAL_HAND_RIGHT: return INTERACTION_LAYER_RIGHT_HAND;
    }
    return 0;
}

// The parent is set between body components, so a null parent and a parent without body share one null node; the order of the two
// body reads is that of CBaseEntity::FollowEntity, server.dll:0x3ac830.
static inline void SetParentBody(C_BaseEntity::CBodyComponentPtr* pBody, C_BaseEntity::CBodyComponentPtr* pParentBody, CUtlStringToken nAttachName) {
    SceneNode_SetParent(pBody->m_pSceneNode, pParentBody ? pParentBody->m_pSceneNode : nullptr, nAttachName, nullptr);
}

static inline bool IsDeleteInProgress(const CEntityIdentity* pIdentity) { return (pIdentity->m_flags & (1 << 9)) != 0; }

static inline void SetParent(C_BaseEntity* pEntity, C_BaseEntity* pParent, CUtlStringToken nAttachName) {
    if (pParent && IsDeleteInProgress(pEntity->m_pEntity))
        return;
    SetParentBody(pEntity->m_CBodyComponent, pParent ? pParent->m_CBodyComponent : nullptr, nAttachName);
}

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040

// guess: name; a copy of the handle made from its two parts
static inline CEntityHandle CopyHandleParts(const CEntityHandle& hEntity) {
    return CEntityHandle(EntityHandleParts_t(EntityHandleEntryIndex(hEntity), hEntity.m_Index >> CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS).m_Index);
}

static inline C_BaseEntity* EntityFromHandleParts(CEntityHandle hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int nEntry = EntityHandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pGameEntitySystem->m_EntityList.m_pIdentityChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return reinterpret_cast<C_BaseEntity*>(pIdentity->m_pInstance);
}

enum : uint32_t { ATTRIBUTE_KEY_TYPE_EHANDLE = 2u << 27 };

// client.dll:0x7a4920 (458 B)
void C_BaseVRHandAttachment::AttachToHand(C_PropVRHand* pOldHand, C_PropVRHand* pHand, bool bSetParent) {
    if (bSetParent)
        SetParent(this, pHand, CUtlStringToken());
    uint64_t nHandLayer = HandLayer(pHand->m_LiteralHandType);
    CollisionProp_AddInteractsAs(&m_Collision, nHandLayer | INTERACTION_LAYER_HAND_ATTACHMENT);
    CollisionProp_AddInteractsExclude(&m_Collision, nHandLayer | INTERACTION_LAYER_HELD_BY_HAND);
    C_PropVRHand* pAttachedHand = static_cast<C_PropVRHand*>(EntityFromHandleParts(CopyHandleParts(m_hAttachedHand)));
    CVRHMDAvatar* pAvatar = pAttachedHand ? pAttachedHand->GetHMDAvatar() : nullptr;
    CEntityHandle hAvatar;
    SetHandleFromEntity(hAvatar, reinterpret_cast<CEntityInstance*>(pAvatar));
    AttributesOf(this)->m_List.SetAttribute(ATTRIBUTE_KEY_TYPE_EHANDLE | ATTRIBUTE_HMD_AVATAR, hAvatar.m_Index, nullptr);
}
