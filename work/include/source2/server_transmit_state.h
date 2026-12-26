#pragma once
// src: public Source SDK edict.h FL_EDICT_ values and baseentity.h CBaseEntity::SetTransmitState, as server.dll expands them
//      (server.dll:0x3a40b6, 0x3a40fc, 0x3a416b, 0x9440c9, 0x944150). In this build each flag is one bit lower than in the SDK.
#include "source2/server_entities.h"
#include "source2/server_filter_model.h" // GetBodyComponent

enum : uint32_t {
    FL_EDICT_FULLCHECK = 0,
    FL_EDICT_ALWAYS = 1 << 2,
    FL_EDICT_DONTSEND = 1 << 3,
    FL_EDICT_PVSCHECK = 1 << 4,
};

inline uint32_t SetTransmitState(CBaseEntity* pEntity, uint32_t nFlag) {
    uint32_t nFlags = pEntity->m_NetworkTransmitComponent.m_nTransmitFlags;
    nFlags &= ~(FL_EDICT_ALWAYS | FL_EDICT_PVSCHECK | FL_EDICT_DONTSEND);
    nFlags |= nFlag;
    pEntity->m_NetworkTransmitComponent.m_nTransmitFlags = nFlags;
    return nFlags;
}

// guess: name; the entity effects as single bits (`shr; test 1`)
inline bool IsBitSet(uint32_t nFlags, int nBit) { return (nFlags >> nBit) & 1; }

// src: public Source SDK CBaseEntity::FirstMoveChild; here the entity that owns the first child scene node
inline void* FirstMoveChild(const CBaseEntity* pEntity) {
    CGameSceneNode* pChild = static_cast<CGameSceneNode*>(pEntity->m_pGameSceneNode->m_pChild);
    return pChild ? pChild->m_pOwner : nullptr;
}

// guess: name. The model of the entity's skeleton (the second half of CBaseEntity::HasVisibleModel, server.dll:0x7d8400).
inline void* GetSkeletonModel(const CBaseEntity* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_modelState.m_hModel : nullptr;
}
