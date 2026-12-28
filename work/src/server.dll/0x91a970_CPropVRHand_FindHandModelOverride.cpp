// src: RTTI .?AVCPropVRHand@@, .?AVCVRHandModelOverride@@; script names from the class description server.dll:0x91da10.
#define GAME_DLL
#include "source2/server_prop_vr_hand.h"
#include "source2/server_entity_component.h"
#include "source2/server_entity_handle_lookup.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*);

inline const char* GetModelName(const CBaseEntity* pEntity) {
    CGameSceneNode* pNode = GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode;
    const CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pNode->GetSkeletonForAnim());
    if (pSkeleton && pSkeleton->m_modelState.m_ModelName.m_pString)
        return pSkeleton->m_modelState.m_ModelName.m_pString;
    return "";
}

inline CBaseVRHandAttachment* AttachmentFromHandle(const CHandle<CBaseVRHandAttachment>& hAttachment) {
    return static_cast<CBaseVRHandAttachment*>(EntityInstanceFromHandle(g_pEntityList, hAttachment));
}

// server.dll:0x91a970 (325 B). Shipped does not compare the names when a name is given: the first override is the answer.
int CPropVRHand::FindHandModelOverride(const char* pModelName) {
    for (int i = 0; i < m_hAttachments.Count(); ++i) {
        CVRHandModelOverride* pOverride = dynamic_cast<CVRHandModelOverride*>(AttachmentFromHandle(m_hAttachments[i]));
        if (!pOverride)
            continue;
        if (pModelName || V_stricmp_fast(GetModelName(pOverride), pModelName) == 0)
            return i;
    }
    return -1;
}
