// CBaseAnimating inputs that take a string: InputSetSequence.
// src: str "CBaseAnimating::InputSetSequence", "%s: unexpected parameter type %s, expected a CString\n"
#include "source2/server_entities.h"
#include "source2/server_animating_controller.h"
#include "source2/studio_animation.h"
#include "source2/variant.h"

extern int LOG_ENTITY_SYSTEM;               // src: server.dll:0x1253a4c
const char* GetFieldTypeName(int16_t nType); // src: server.dll:0xa3420; guess: name

inline CBaseAnimatingController* GetAnimationController(const CBaseAnimating* pAnimating) { // guess: name
    CSkeletonInstance* pSkeleton = pAnimating->m_pGameSceneNode->GetSkeletonInstance();
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}
inline CBaseAnimatingController* GetAnimationControllerForUpdate(const CBaseAnimating* pAnimating) { // guess: name
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}
inline CStudioHdr* ModelPtr(const CBaseAnimatingController* pController) {
    CStudioHdr** hModel = static_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    return hModel ? *hModel : nullptr;
}
// public Source SDK baseanimating.h CBaseAnimating::LookupSequence
inline HSequence LookupSequence(const CBaseAnimating* pAnimating, const char* pszLabel) {
    CStudioHdr* pStudioHdr = ModelPtr(GetAnimationController(pAnimating));
    if (!pStudioHdr)
        return HSequence(-1);
    return LookupSequence(pStudioHdr, pszLabel);
}

// The text of a value that is a C string or a pooled string. guess: name
inline const char* VariantCString(const CVariant& value) {
    if (value.m_type == FIELD_CSTRING)
        return value.m_pszString;
    return value.m_pszString ? value.m_pszString : "";
}

// server.dll:0x6f4050 (281 B)
void CBaseAnimating::InputSetSequence(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value) {
    if (value.m_type != FIELD_CSTRING && value.m_type != FIELD_STRING) {
        if (LoggingSystem_IsChannelEnabled(LOG_ENTITY_SYSTEM, LS_ASSERT))
            LoggingSystem_Log(LOG_ENTITY_SYSTEM, LS_ASSERT, "%s: unexpected parameter type %s, expected a CString\n",
                              "CBaseAnimating::InputSetSequence", GetFieldTypeName(value.m_type));
        return;
    }
    int nSequence = LookupSequence(this, VariantCString(value)).m_Value;
    if (nSequence != -1)
        GetAnimationControllerForUpdate(this)->SetSequence(nSequence, 1);
}
