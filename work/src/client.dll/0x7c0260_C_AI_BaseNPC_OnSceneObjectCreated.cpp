// src: RTTI .?AVC_AI_BaseNPC@@ (client.dll vtable 0xe64118) slot 133; str "lighting_origin"
#include "../../include/source2/client_ai_basenpc.h"
#include "../../include/source2/client_props.h"
#include "../../include/source2/interfaces/istringtokensystem.h"
#include "../../include/source2/interfaces/iscenesystem.h"

struct matrix3x4_t;
void VectorITransform(const Vector& in, const matrix3x4_t& transform, Vector& out); // src: client.dll:0xadcf70
extern Vector vec3_origin;  // src: client.dll:0x111d0b0
extern Vector vec3_invalid; // src: client.dll:0x104a860

// The questions about names the model answers. guess: class names
struct CModelSkeletonData {
    int FindBone(CUtlStringToken nName) const; // src: client.dll:0xaebe70, -1 without one
};
struct CModelNames {
    uint8_t LookupAttachment(CUtlStringToken nName) const; // src: client.dll:0xaec5c0, 0 without one
    const CModelSkeletonData* GetSkeleton() const;         // src: client.dll:0xaee480
};

static inline const CModelNames* GetSkeletonModel(const CSkeletonInstance* pSkeleton) {
    void* hModel = pSkeleton->m_modelState.m_hModel;
    return hModel ? *static_cast<const CModelNames**>(hModel) : nullptr;
}
static inline uint8_t LookupAttachmentToken(CSkeletonInstance* pSkeleton, CUtlStringToken nName) {
    uint8_t nAttachment;
    if (pSkeleton->m_pAttachmentOverride && pSkeleton->m_pAttachmentOverride->LookupAttachmentOverride(nName, &nAttachment) == 0)
        return nAttachment;
    void* hModel = pSkeleton->m_modelState.m_hModel;
    return hModel ? (*static_cast<const CModelNames**>(hModel))->LookupAttachment(nName) : 0;
}

// client.dll:0x7c0260 (464 B)
int C_AI_BaseNPC::OnSceneObjectCreated(CSceneObject* pSceneObj) {
    int nResult = C_BaseCombatCharacter::OnSceneObjectCreated(pSceneObj);
    Vector vecLightingOrigin = vec3_invalid;
    Vector vecAttachment = vec3_origin;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    if (GetSkeletonModel(pSkeleton) && LookupAttachmentToken(pSkeleton, MakeStringToken("lighting_origin"))) {
        Vector vecLocal;
        CSkeletonInstance* pAttachSkeleton = m_pGameSceneNode->GetSkeletonInstance();
        pAttachSkeleton->GetAttachmentOrigin(pAttachSkeleton->LookupAttachment("lighting_origin"), &vecAttachment);
        VectorITransform(vecAttachment, *reinterpret_cast<const matrix3x4_t*>(pSceneObj->m_mTransform), vecLocal);
        vecLightingOrigin = vecLocal;
        nResult = 1;
    }
    if (!pSceneObj->m_pExtraData)
        g_pSceneSystem->AllocateExtraData(pSceneObj);
    pSceneObj->m_pExtraData->SetLightingOrigin(vecLightingOrigin);
    pSceneObj->m_pExtraData->m_bUseLightingOrigin = false;
    return nResult;
}
