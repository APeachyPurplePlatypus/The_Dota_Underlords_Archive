// src: RTTI (.?AVC_BaseCombatCharacter@@ in client.dll) + strs "lfoot" (0xe692f8), "rfoot" (0xe692f0)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseCombatCharacter straight-line virtual methods (9 RVAs):
//   GetBodyDirectionACopy (0x7a3400, 27 B), GetBodyDirectionBCopy (0x7a3420, 27 B),
//   GetBodyDirectionCCopy (0x7a3440, 27 B), BodyDirection3D (0x7a6f30, 51 B),
//   IsInFieldOfViewEntity (0x7a6d00, 59 B), BodyAngles (0x7a6e70, 63 B),
//   DoCharacterMuzzleFlash (0x7c1690, 83 B), SetCharacterModel (0x7c0da0, 115 B),
//   BodyDirection2D (0x7a6eb0, 126 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3 /fp:fast`)

#define SOURCE2_NO_GLOBAL_NEW
#include <intrin.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct CMathHelpers {
    static void AngleVectors(const QAngle& angles, Vector* pForward, Vector* pRight, Vector* pUp); // src: client.dll:0xad5b70
};

struct ConVarClientInt {
    void* m_pVtable;
    void* m_pNext;
    int32_t m_bRegistered;
    int32_t m_nAlign14;
    const char* m_pszName;
    const char* m_pszHelpString;
    int64_t m_nFlags;
    void* m_pIConVarVtable;
    void* m_pParent;
    const char* m_pszDefaultValue;
    const char* m_pszString;
    int32_t m_StringLength;
    float m_fValue;
    int32_t m_nValue; // +0x58
};
static_assert(offsetof(ConVarClientInt, m_nValue) == 0x58, "ConVarClientInt::m_nValue offset");
extern ConVarClientInt* g_pMuzzleFlashVar; // src: client.dll:0x1163d38

// client.dll:0x7a3400 (27 B)
Vector C_BaseCombatCharacter::GetBodyDirectionACopy() {
    return BodyDirectionA();
}

// client.dll:0x7a3420 (27 B)
Vector C_BaseCombatCharacter::GetBodyDirectionBCopy() {
    return BodyDirectionB();
}

// client.dll:0x7a3440 (27 B)
Vector C_BaseCombatCharacter::GetBodyDirectionCCopy() {
    return BodyDirectionC();
}

// client.dll:0x7a6f30 (51 B)
Vector C_BaseCombatCharacter::BodyDirection3D() {
    QAngle ang = BodyAnglesV();
    Vector vForward;
    CMathHelpers::AngleVectors(ang, &vForward, nullptr, nullptr);
    return vForward;
}

// client.dll:0x7a6d00 (59 B)
bool C_BaseCombatCharacter::IsInFieldOfViewEntity(C_BaseEntity* pEnt) {
    return IsInFieldOfViewVec(pEnt->WorldSpaceCenterV());
}

// client.dll:0x7a6e70 (63 B)
QAngle C_BaseCombatCharacter::BodyAngles() {
    return m_pGameSceneNode->GetAbsAngles();
}

// client.dll:0x7c1690 (83 B)
void C_BaseCombatCharacter::DoCharacterMuzzleFlash() {
    if (!g_pMuzzleFlashVar->m_nValue) {
        return;
    }
    C_BaseAnimating* pWeapon = GetActiveWeapon();
    if (pWeapon) {
        pWeapon->DoMuzzleFlash();
        return;
    }
    uint8_t nNext = (m_nMuzzleFlashParity + 1) & 3;
    if (m_nMuzzleFlashParity != nNext) {
        m_nMuzzleFlashParity = nNext;
    }
}

// client.dll:0x7c0da0 (115 B)
void C_BaseCombatCharacter::SetCharacterModel(WearableModelArg_t arg1, WearableModelArg_t arg2) {
    BaseSetModel(arg1, arg2);
    if (GetModel()) {
        m_leftFootAttachment = LookupAttachment("lfoot");
        m_rightFootAttachment = LookupAttachment("rfoot");
    }
}

// client.dll:0x7a6eb0 (126 B)
Vector C_BaseCombatCharacter::BodyDirection2D() {
    Vector vDir = BodyDirection3DV();
    vDir.z = 0.0f;
    float flLen = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(vDir.x * vDir.x + vDir.y * vDir.y)));
    if (flLen != 0.0f) {
        float flInv = 1.0f / flLen;
        vDir.x *= flInv;
        vDir.y *= flInv;
    } else {
        vDir.x = 0.0f;
        vDir.y = 0.0f;
    }
    return vDir;
}
