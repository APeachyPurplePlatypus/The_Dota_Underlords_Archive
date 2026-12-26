#pragma once
// src: str ("OnDialogActivatorChanged" @ 0xd00d70, "CPointClientUIDialog" @ 0xd00d88,
//           "CEnvCombinedLightProbeVolume" @ 0xd610b8, "CEnvSky" @ 0xd63988,
//           "CSprite" @ 0xd71a20, "CBaseAnimatingOverlayController" @ 0xd82820,
//           "C_BaseFlex" @ 0xd83398, "C_RopeKeyframe" @ 0xd84be8,
//           "C_SceneEntity" @ 0xd84f88, "C_ServerRagdoll" @ 0xd87158 in client.dll)
//      disasm client.dll:0x07c650..0x310c60 (9 bound field-change callback registrars)
// Canonical Source 2 client network field-change callback registration interface.

#include <stddef.h>
#include <stdint.h>

struct CFieldChangeDelegate {
    void* m_pObject;          // +0x00
    void (*m_pfnCallback)();  // +0x08
};
static_assert(sizeof(CFieldChangeDelegate) == 0x10, "CFieldChangeDelegate size");

class INetworkFieldChangeRegistry {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void RegisterFieldChangeCallback(
        const char* pszCallbackName,
        const char* pszClassName,
        int32_t nKind,
        const CFieldChangeDelegate* pDelegate,
        int32_t nPriority,
        uint32_t nFlags); // slot 23 (+0xb8)
};

extern INetworkFieldChangeRegistry* g_pNetworkFieldChangeRegistry; // src: client.dll:0x111be00
extern void* GetStaticFieldChangeDelegateTarget(void* pObj);       // src: client.dll:0x074420

// Callback targets (client.dll)
extern void FieldChange_OnDialogActivatorChanged();        // src: client.dll:0x07c430
extern void FieldChange_CombinedLightProbeStateChanged();  // src: client.dll:0x265e90
extern void FieldChange_SkyStateChanged();                 // src: client.dll:0x277250
extern void FieldChange_DefaultEntityNotify();             // src: client.dll:0x074100
extern void FieldChange_OnOverlaysChanged2();              // src: client.dll:0x5fb7d0
extern void FieldChange_OnViewTargetChanged();             // src: client.dll:0x7d6280
extern void FieldChange_RecomputeSprings();                // src: client.dll:0x801b00
extern void FieldChange_OnResetClientTime();               // src: client.dll:0x803e40

// 9 registrar callbacks invoked on field-change registration pass (nReason == 1)
void RegisterFieldChange_CPointClientUIDialog(int32_t nReason);            // src: client.dll:0x07c650
void RegisterFieldChange_CEnvCombinedLightProbeVolume(int32_t nReason);    // src: client.dll:0x2662c0
void RegisterFieldChange_CEnvSky(int32_t nReason);                         // src: client.dll:0x277bd0
void RegisterFieldChange_CSprite(int32_t nReason);                         // src: client.dll:0x29e5d0
void RegisterFieldChange_CBaseAnimatingOverlayController(int32_t nReason); // src: client.dll:0x2fabd0
void RegisterFieldChange_C_BaseFlex(int32_t nReason);                      // src: client.dll:0x2fe850
void RegisterFieldChange_C_RopeKeyframe(int32_t nReason);                  // src: client.dll:0x307e10
void RegisterFieldChange_C_SceneEntity(int32_t nReason);                   // src: client.dll:0x308510
void RegisterFieldChange_C_ServerRagdoll(int32_t nReason);                 // src: client.dll:0x310c60
