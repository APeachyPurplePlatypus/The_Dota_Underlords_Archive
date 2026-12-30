// src: RTTI (.?AVCPointCommentaryNode@@ slot 7 = Spawn in server.dll);
//      public Source SDK game/server/commentarysystem.cpp (CPointCommentaryNode::Spawn);
//      str ("models/extras/info_speech.vmdl", "idle").
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/fieldtype.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_effects.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_entity_think.h"
#include "source2/server_func_wall_toggle.h"
#include "source2/server_point_commentary.h"
#include "source2/studio_animation.h"
#include "source2/studio_hdr.h"

enum {
    EF_NOSHADOW = 0x010, // public Source SDK const.h
    SOLID_BBOX = 2,      // public Source SDK const.h
};

static inline const char* GetEntityKeyValueString(const CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(const_cast<CEntityKeyValues*>(pKV), nKeyHash);
    if (value.m_nType == FIELD_CSTRING) {
        const char* pszVal = static_cast<const char*>(value.m_pValue);
        if (pszVal && pszVal[0] != '\0') {
            return pszVal;
        }
    }
    return pszDefault;
}

static inline CSkeletonAnimationController* GetAnimationController(const CBaseEntity* pEntity) { // guess: name
    CSkeletonInstance* pSkeleton = pEntity->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

static inline CSkeletonAnimationController* GetAnimationControllerForUpdate(CBaseEntity* pEntity) { // guess: name
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

static inline CStudioHdr* ModelPtr(const CSkeletonAnimationController* pController) { // guess: name
    CStudioHdr** hModel = static_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    return hModel ? *hModel : nullptr;
}

// public Source SDK baseanimating.h CBaseAnimating::LookupSequence
static inline HSequence LookupSequence(const CBaseAnimating* pAnimating, const char* pszLabel) {
    CStudioHdr* pStudioHdr = ModelPtr(GetAnimationController(pAnimating));
    if (!pStudioHdr)
        return HSequence(-1);
    return LookupSequence(pStudioHdr, pszLabel);
}

static inline void ResetSequence(CBaseEntity* pEntity, HSequence hSequence) {
    GetAnimationControllerForUpdate(pEntity)->SetSequence(hSequence, 1);
}

NETWORK_VAR_CHANGER(CPointCommentaryNode, m_iNodeNumber)
NETWORK_VAR_CHANGER(CPointCommentaryNode, m_iNodeNumberMax)

// server.dll:0x80d430 (743 B)
void CPointCommentaryNode::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseAnimating::Spawn(pKeyValues);

    const char* pszSafePath = GetEntityKeyValueString(pKeyValues, 0xc8bfbc06u, "");
    const char* pszModel = pszSafePath;
    if (!pszSafePath) {
        pszSafePath = "";
    }
    SetModel(*pszSafePath ? pszModel : "models/extras/info_speech.vmdl");
    FuncWallToggleDetail::BaseModelEntityApplySpawnKeyValues(this, pKeyValues);

    CollisionProp_SetCollisionBounds(&m_Collision, Vector(-16.0f, -16.0f, -16.0f), Vector(16.0f, 16.0f, 16.0f));
    CollisionProp_SetSolid(&m_Collision, SOLID_BBOX);
    AddEffects(this, EF_NOSHADOW);

    HSequence hSequence = LookupSequence(this, "idle");
    ResetSequence(this, hSequence);

    Entity_SetThink(this, static_cast<BASEPTR>(&CPointCommentaryNode::SpinThink), 0.0f, ThinkContextToken(), nullptr);
    Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());

    SetNetworkVar<CPointCommentaryNode_NetworkVar_m_iNodeNumber>(m_iNodeNumber, 0);
    SetNetworkVar<CPointCommentaryNode_NetworkVar_m_iNodeNumberMax>(m_iNodeNumberMax, 0);

    if (m_bDisabled) {
        AddEffects(this, EF_NODRAW);
    } else {
        RemoveEffects(this, EF_NODRAW);
    }
}
