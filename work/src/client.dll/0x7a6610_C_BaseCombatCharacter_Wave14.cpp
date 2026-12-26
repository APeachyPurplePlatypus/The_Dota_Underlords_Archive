// src: RTTI (.?AVC_BaseCombatCharacter@@ in client.dll) + strs "lfoot" (0xe692f8), "rfoot" (0xe692f0)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseCombatCharacter Wave 14 methods (2 RVAs in client.dll, +513 B):
//   OnCombatCharacterPostDataChanged (0x7c0cc0, 217 B), FInViewConeDot (0x7a6d40, 296 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct CCombatCharacterHelpers {
    static uint32_t GetModelFlags(void* pModel);                                       // src: client.dll:0xaef220
    static void BaseModelOnDataChanged(C_BaseModelEntity* pEnt, uint32_t nUpdateType); // src: client.dll:0x5ff350
};

static inline bool CheckViewConeDotHelper(const Vector& vecSpot, const Vector& vecEye, const Vector& vecForward, float flCosHalfFov) {
    Vector vecLOS;
    vecLOS.x = vecSpot.x - vecEye.x;
    vecLOS.y = vecSpot.y - vecEye.y;
    vecLOS.z = vecSpot.z - vecEye.z;

    float flDot = vecLOS.y * vecForward.y + vecLOS.x * vecForward.x + vecLOS.z * vecForward.z;
    if (!(flCosHalfFov > 0.0f)) {
        if (flDot > 0.0f) {
            return true;
        }
        float flLenSqr = vecLOS.y * vecLOS.y + vecLOS.x * vecLOS.x + vecLOS.z * vecLOS.z;
        return (flLenSqr * flCosHalfFov * flCosHalfFov) >= (flDot * flDot);
    }
    if (!(flDot >= 0.0f)) {
        return false;
    }
    float flLenSqr = vecLOS.y * vecLOS.y + vecLOS.x * vecLOS.x + vecLOS.z * vecLOS.z;
    return (flDot * flDot) >= (flLenSqr * flCosHalfFov * flCosHalfFov);
}

// client.dll:0x7c0cc0 (217 B)
void C_BaseCombatCharacter::OnCombatCharacterPostDataChanged(uint32_t nUpdateType) {
    CCombatCharacterHelpers::BaseModelOnDataChanged(this, nUpdateType);
    AddToEntityList(1, 0);
    if (nUpdateType > 1) {
        void* pModel = GetModel();
        if (pModel) {
            m_bIsStaticProp = ((CCombatCharacterHelpers::GetModelFlags(pModel) >> 10) & 1u) == 0;
        }
        m_bInitModelEffects = true;
        AddToEntityList(1, 0);
        BaseAnimatingPostModel();
    }
    InitPhonemeStrings();
    if (nUpdateType == 2) {
        BaseFlexPostDataA();
        BaseFlexPostDataB();
    }
    if (GetModel()) {
        m_leftFootAttachment = LookupAttachment("lfoot");
        m_rightFootAttachment = LookupAttachment("rfoot");
    }
}

// client.dll:0x7a6d40 (296 B)
bool C_BaseCombatCharacter::FInViewConeDot(const Vector& vecSpot) {
    Vector vecEye = GetRenderOrigin();
    float flCosHalfFov = m_flFieldOfView;
    vecEye.z = vecSpot.z;
    return CheckViewConeDotHelper(vecSpot, vecEye, BodyDirection2DV(), flCosHalfFov);
}
