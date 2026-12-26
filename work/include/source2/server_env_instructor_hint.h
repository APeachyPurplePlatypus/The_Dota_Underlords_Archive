#pragma once
// src: RTTI (.?AVCEnvInstructorHint@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvInstructorHint 0x4b0 [24 fields], base CPointEntity 0x440);
//      str ("instructor_server_hint_stop", "hint_name", "hint_entindex");
//      reads server_entities.h read-only.
// Standalone Source 2 server CEnvInstructorHint header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "server_entities.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

class IHintGameEvent {
public:
    virtual void Ge0(); virtual void Ge1(); virtual void Ge2(); virtual void Ge3();
    virtual void Ge4(); virtual void Ge5(); virtual void Ge6(); virtual void Ge7();
    virtual void Ge8(); virtual void Ge9(); virtual void Ge10(); virtual void Ge11();
    virtual void Ge12();
    virtual void SetInt(const char* pszKey, int32_t nValue);        // slot 13 (+0x68)
    virtual void Ge14(); virtual void Ge15();
    virtual void SetString(const char* pszKey, const char* pszVal); // slot 16 (+0x80)
};

class IHintGameEventManager {
public:
    virtual void Em0(); virtual void Em1(); virtual void Em2(); virtual void Em3();
    virtual void Em4(); virtual void Em5();
    virtual IHintGameEvent* CreateEvent(const char* pszName, bool bForce, void* pCookie); // slot 6 (+0x30)
    virtual bool FireEvent(IHintGameEvent* pEvent, bool bDontBroadcast);                  // slot 7 (+0x38)
};

extern IHintGameEventManager* g_pHintGameEventManager; // src: server.dll:0x12b3870
extern uint32_t g_nHintStopEventCookie;                // src: server.dll:0x12b5720

namespace EnvInstructorHintDetail {

class CPointEntityDtorBase : public CPointEntity {
public:
    virtual ~CPointEntityDtorBase() override; // src: server.dll:0x7d01c0 (CBaseEntity::~CBaseEntity)
};
static_assert(sizeof(CPointEntityDtorBase) == 0x440, "CPointEntityDtorBase size");

} // namespace EnvInstructorHintDetail

// ---- CEnvInstructorHint (schema server.dll.json: sizeof 0x4b0, 24 fields, base CPointEntity 0x440) ----
class CEnvInstructorHint : public EnvInstructorHintDetail::CPointEntityDtorBase {
public:
    virtual ~CEnvInstructorHint() override; // server.dll:0x821300 (208 B, ??_GCEnvInstructorHint)
    void InputShowHint(inputdata_t& inputdata); // src: server.dll:0x821510 (datadesc str "InputShowHint" / "ShowHint")
    void InputEndHint(inputdata_t& inputdata); // server.dll:0x821bf0 (156 B; datadesc str "InputEndHint" / "EndHint")

    CUtlSymbolLarge m_iszName;               // +0x440
    CUtlSymbolLarge m_iszReplace_Key;        // +0x448
    CUtlSymbolLarge m_iszHintTargetEntity;   // +0x450
    int32_t m_iTimeout;                      // +0x458
    int32_t m_iDisplayLimit;                 // +0x45c
    CUtlSymbolLarge m_iszIcon_Onscreen;      // +0x460
    CUtlSymbolLarge m_iszIcon_Offscreen;     // +0x468
    CUtlSymbolLarge m_iszCaption;            // +0x470
    CUtlSymbolLarge m_iszActivatorCaption;   // +0x478
    uint32_t m_Color;                        // +0x480
    float m_fIconOffset;                     // +0x484
    float m_fRange;                          // +0x488
    uint8_t m_iPulseOption;                  // +0x48c
    uint8_t m_iAlphaOption;                  // +0x48d
    uint8_t m_iShakeOption;                  // +0x48e
    bool m_bStatic;                          // +0x48f
    bool m_bNoOffscreen;                     // +0x490
    bool m_bForceCaption;                    // +0x491
    alignas(4) int32_t m_iInstanceType;      // +0x494
    bool m_bSuppressRest;                    // +0x498
    alignas(8) CUtlSymbolLarge m_iszBinding; // +0x4a0
    bool m_bAllowNoDrawTarget;               // +0x4a8
    bool m_bAutoStart;                       // +0x4a9
    bool m_bLocalPlayerOnly;                 // +0x4aa
};
static_assert(offsetof(CEnvInstructorHint, m_iszName) == 0x440, "CEnvInstructorHint::m_iszName");
static_assert(offsetof(CEnvInstructorHint, m_Color) == 0x480, "CEnvInstructorHint::m_Color");
static_assert(offsetof(CEnvInstructorHint, m_iInstanceType) == 0x494, "CEnvInstructorHint::m_iInstanceType");
static_assert(offsetof(CEnvInstructorHint, m_iszBinding) == 0x4a0, "CEnvInstructorHint::m_iszBinding");
static_assert(offsetof(CEnvInstructorHint, m_bAutoStart) == 0x4a9, "CEnvInstructorHint::m_bAutoStart");
static_assert(sizeof(CEnvInstructorHint) == 0x4b0, "CEnvInstructorHint size");
