// src: str (9 Source 2 client network field-change callback registrars in client.dll:0x07c650..0x310c60)
//      disasm client.dll:0x07c650 (100 B), 0x2662c0 (100 B), 0x277bd0 (100 B), 0x29e5d0 (100 B),
//             0x2fabd0 (100 B), 0x2fe850 (97 B), 0x307e10 (100 B), 0x308510 (100 B), 0x310c60 (100 B)
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_network_field_change_callbacks.h"

static inline void RegisterBoundFieldChangeCallback(
    int32_t nReason,
    const char* pszCallbackName,
    const char* pszClassName,
    int32_t nKind,
    void (*pfnCallback)(),
    int32_t nPriority,
    uint32_t nFlags) {
    if (nReason == 1) {
        CFieldChangeDelegate del;
        del.m_pObject = GetStaticFieldChangeDelegateTarget(nullptr);
        del.m_pfnCallback = pfnCallback;
        g_pNetworkFieldChangeRegistry->RegisterFieldChangeCallback(
            pszCallbackName, pszClassName, nKind, &del, nPriority, nFlags);
    }
}

// client.dll:0x07c650 (100 B)
void RegisterFieldChange_CPointClientUIDialog(int32_t nReason) {
    RegisterBoundFieldChangeCallback(
        nReason, "OnDialogActivatorChanged", "CPointClientUIDialog",
        3, &FieldChange_OnDialogActivatorChanged, 1, 0x80000000u);
}

// client.dll:0x2662c0 (100 B)
void RegisterFieldChange_CEnvCombinedLightProbeVolume(int32_t nReason) {
    RegisterBoundFieldChangeCallback(
        nReason, "StateChanged", "CEnvCombinedLightProbeVolume",
        3, &FieldChange_CombinedLightProbeStateChanged, 0, 0x80000000u);
}

// client.dll:0x277bd0 (100 B)
void RegisterFieldChange_CEnvSky(int32_t nReason) {
    RegisterBoundFieldChangeCallback(
        nReason, "SkyStateChanged", "CEnvSky",
        3, &FieldChange_SkyStateChanged, 0, 0x80000000u);
}

// client.dll:0x29e5d0 (100 B)
void RegisterFieldChange_CSprite(int32_t nReason) {
    RegisterBoundFieldChangeCallback(
        nReason, "OnSpriteScaleChanged", "CSprite",
        3, &FieldChange_DefaultEntityNotify, 1, 0x80000000u);
}

// client.dll:0x2fabd0 (100 B)
void RegisterFieldChange_CBaseAnimatingOverlayController(int32_t nReason) {
    RegisterBoundFieldChangeCallback(
        nReason, "OnOverlaysChanged2", "CBaseAnimatingOverlayController",
        3, &FieldChange_OnOverlaysChanged2, 1, 0x7FFFFFFFu);
}

// client.dll:0x2fe850 (97 B)
void RegisterFieldChange_C_BaseFlex(int32_t nReason) {
    RegisterBoundFieldChangeCallback(
        nReason, "OnViewTargetChanged", "C_BaseFlex",
        0, &FieldChange_OnViewTargetChanged, 1, 0x80000000u);
}

// client.dll:0x307e10 (100 B)
void RegisterFieldChange_C_RopeKeyframe(int32_t nReason) {
    RegisterBoundFieldChangeCallback(
        nReason, "RecomputeSprings", "C_RopeKeyframe",
        3, &FieldChange_RecomputeSprings, 1, 0x80000000u);
}

// client.dll:0x308510 (100 B)
void RegisterFieldChange_C_SceneEntity(int32_t nReason) {
    RegisterBoundFieldChangeCallback(
        nReason, "OnResetClientTime", "C_SceneEntity",
        3, &FieldChange_OnResetClientTime, 1, 0x80000000u);
}

// client.dll:0x310c60 (100 B)
void RegisterFieldChange_C_ServerRagdoll(int32_t nReason) {
    RegisterBoundFieldChangeCallback(
        nReason, "ragAnglesChanged", "C_ServerRagdoll",
        3, &FieldChange_DefaultEntityNotify, 0, 0x80000000u);
}
