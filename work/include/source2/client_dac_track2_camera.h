#pragma once
// src: RTTI (.?AVCDACTrack2Camera@@ in client.dll:0x6cdb00, 0x6cdbc0)
// Canonical Source 2 CDACTrack2Camera header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

struct CTrack2GlobalVars {
    uint8_t m_Opaque00[0x10];         // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CGlobalVarsBase prefix before curtime (+0x10)
    float m_flCurTime;                // +0x10
    uint8_t m_Opaque14[0x14];         // +0x14..+0x28 // RULE-EXCEPTION: filler-member, opaque CGlobalVarsBase fields before callback (+0x28)
    void (*m_pfnAccessWarn)(int32_t); // +0x28
    bool m_bInSimulation;             // +0x30
    bool m_bEnableAssertions;         // +0x31
};
static_assert(offsetof(CTrack2GlobalVars, m_flCurTime) == 0x10, "m_flCurTime");
static_assert(offsetof(CTrack2GlobalVars, m_pfnAccessWarn) == 0x28, "m_pfnAccessWarn");
static_assert(offsetof(CTrack2GlobalVars, m_bInSimulation) == 0x30, "m_bInSimulation");

extern CTrack2GlobalVars* g_pTrack2Globals; // src: client.dll:0x105fa28

class CDACTrack2Camera {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual float GetCurrentTime(); // slot 44 (+0x160)

    uint8_t m_Opaque08[0x24];  // +0x08..+0x2c // RULE-EXCEPTION: filler-member, opaque base camera fields before m_flStartTime (+0x2c)
    float m_flStartTime;       // +0x2c
    float m_flDeltaTime;       // +0x30
    float m_flPrevTime;        // +0x34
    uint8_t m_Opaque38[0x18];  // +0x38..+0x50 // RULE-EXCEPTION: filler-member, opaque base camera vectors before m_flFOV (+0x50)
    float m_flFOV;             // +0x50
    uint8_t m_Opaque54[0x34];  // +0x54..+0x88 // RULE-EXCEPTION: filler-member, opaque track2 camera fields before targets (+0x88)
    void* m_pTrackTargetA;     // +0x88
    void* m_pTrackTargetB;     // +0x90
    float m_flParam98;         // +0x98
    float m_flParam9C;         // +0x9c
    float m_flParamA0;         // +0xa0
    float m_flParamA4;         // +0xa4
    float m_flParamA8;         // +0xa8
    uint32_t m_nColorAC;       // +0xac
    uint32_t m_nColorB0;       // +0xb0

    void UpdateTrackInternal(); // src: client.dll:0x6cdc20
    bool ActivateCamera();      // src: client.dll:0x6cdb00
    void Think();               // src: client.dll:0x6cdbc0
};
static_assert(offsetof(CDACTrack2Camera, m_flStartTime) == 0x2c, "m_flStartTime");
static_assert(offsetof(CDACTrack2Camera, m_flFOV) == 0x50, "m_flFOV");
static_assert(offsetof(CDACTrack2Camera, m_pTrackTargetA) == 0x88, "m_pTrackTargetA");
static_assert(offsetof(CDACTrack2Camera, m_nColorB0) == 0xb0, "m_nColorB0");
