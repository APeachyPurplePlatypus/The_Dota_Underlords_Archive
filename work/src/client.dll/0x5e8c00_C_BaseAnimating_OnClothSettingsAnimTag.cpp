// src: RTTI (.?AV?$CAnimTagListenerHelper@VIClothSettingsAnimTag@@@@ in client.dll);
//      disasm client.dll:0x5e8c00..0x5e8d09 (265 B, 5-chunk CHAININFO);
//      reads client_entities.h, client_softbody_attr_executor.h 100% read-only.

#include <float.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/client_softbody_attr_executor.h"

class IModelStateSkeletonSource : public ISoftbodyAttrTarget {
};

class IClothSettingsAnimTagOps : public IClothSettingsAnimTag {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual float GetTargetValue();  // slot 3 (+0x18) src: guess - cloth stiffness/target weight
    virtual float GetFadeInTime();   // slot 4 (+0x20) src: guess - fade-in duration
    virtual float GetFadeOutTime();  // slot 5 (+0x28) src: guess - fade-out duration
    virtual uint32_t GetSettingToken(); // slot 6 (+0x30) src: guess - cloth setting string token
};

// client.dll:0x5e8c00 (265 B, 5ch): C_BaseAnimating::OnClothSettingsAnimTag
void C_BaseAnimating_OnClothSettingsAnimTag(C_BaseAnimating* pEnt, IClothSettingsAnimTagOps* pTag, const int32_t& nStatus) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEnt->m_pGameSceneNode->GetSkeletonForAnim());
    IModelStateSkeletonSource* pCloth = pSkeleton->m_modelState.m_pSkeletonSource;
    if (!pCloth) {
        return;
    }

    switch (nStatus) {
    case 1: {
        float flFadeIn = pTag->GetFadeInTime();
        float flRate = (flFadeIn > FLT_EPSILON) ? (1.0f / flFadeIn) : 0.0f;
        pCloth->SetSoftbodyAttr(1, 0.0f, pTag->GetTargetValue(), flRate, pTag->GetSettingToken());
        break;
    }
    case 2: {
        float flFadeOut = pTag->GetFadeOutTime();
        float flRate = (flFadeOut > FLT_EPSILON) ? (1.0f / flFadeOut) : 0.0f;
        pCloth->SetSoftbodyAttr(1, 0.0f, 0.0f, flRate, pTag->GetSettingToken());
        break;
    }
    default:
        break;
    }
}
