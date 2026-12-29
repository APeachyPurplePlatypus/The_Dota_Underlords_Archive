// src: RTTI (.?AV?$CAnimTagListenerHelper@VIClothSettingsAnimTag@@@@ in server.dll);
//      disasm server.dll:0x6f5880..0x6f5989 (265 B, 5-chunk CHAININFO), CBaseAnimating vtable slot 239 (+0x778);
//      server counterpart of client.dll:0x5e8c00 (C_BaseAnimating::OnClothSettingsAnimTag).

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/anim_tag_listener_helper.h"
#include "source2/client_softbody_attr_executor.h"
#include "source2/skeleton_post_graph_ik.h"

// server.dll:0x6f5880 (265 B, 5ch): CBaseAnimating::OnClothSettingsAnimTag (slot 239)
void CBaseAnimating_OnClothSettingsAnimTag(CBaseAnimating* pEnt, IClothSettingsAnimTag* pTag, const int32_t& nStatus) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEnt->m_pGameSceneNode->GetSkeletonForAnim());
    ISoftbodyAttrTarget* pCloth = reinterpret_cast<ISoftbodyAttrTarget*>(pSkeleton->m_modelState.m_pSkeletonSource);
    if (!pCloth) {
        return;
    }

    switch (nStatus) {
    case ANIM_TAG_STARTED: {
        float flFadeIn = pTag->GetFadeInTime();
        float flRate = (flFadeIn > FLT_EPSILON) ? (1.0f / flFadeIn) : 0.0f;
        pCloth->SetSoftbodyAttr(1, 0.0f, pTag->GetTargetValue(), flRate, pTag->GetSettingToken());
        break;
    }
    case ANIM_TAG_ENDED: {
        float flFadeOut = pTag->GetFadeOutTime();
        float flRate = (flFadeOut > FLT_EPSILON) ? (1.0f / flFadeOut) : 0.0f;
        pCloth->SetSoftbodyAttr(1, 0.0f, 0.0f, flRate, pTag->GetSettingToken());
        break;
    }
    default:
        break;
    }
}
