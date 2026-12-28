#pragma once
// src: RTTI (.?AVCTriggerLook@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerLook 0x8a8 [15 fields], base CBaseTrigger 0x7e0);
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h & server_entities.h read-only.
// Standalone Source 2 server CTriggerLook header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger_multiple.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

// ---- CTriggerLook (schema server.dll.json: sizeof 0x8a8, 15 fields, base CBaseTrigger 0x7e0) ----
class CTriggerLook : public CTriggerOnce {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    // public Source SDK game/server/triggers.cpp
    void StartTouch(CBaseEntity* pOther) override; // slot 117, server.dll:0x975230
    void EndTouch(CBaseEntity* pOther) override;   // slot 119, server.dll:0x975570
    void TimeoutThink();                           // server.dll:0x975440
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags); // server.dll:0x9760e0 (204 B)

    CBaseHandle m_hLookTarget;          // +0x808
    float m_flFieldOfView;              // +0x80c
    float m_flLookTime;                 // +0x810
    float m_flLookTimeTotal;            // +0x814
    float m_flLookTimeLast;             // +0x818
    float m_flTimeoutDuration;          // +0x81c
    bool m_bTimeoutFired;               // +0x820
    bool m_bIsLooking;                  // +0x821
    bool m_b2DFOV;                      // +0x822
    bool m_bUseVelocity;                // +0x823
    CBaseHandle m_hActivator;           // +0x824
    bool m_bTestOcclusion = false;      // +0x828 (inline constructor, schema class ops 0x9873e0)
    CEntityIOOutput m_OnTimeout;        // +0x830..+0x858
    CEntityIOOutput m_OnStartLook;      // +0x858..+0x880
    CEntityIOOutput m_OnEndLook;       // +0x880..+0x8a8
};
static_assert(offsetof(CTriggerLook, m_hLookTarget) == 0x808, "CTriggerLook::m_hLookTarget");
static_assert(offsetof(CTriggerLook, m_flLookTimeTotal) == 0x814, "CTriggerLook::m_flLookTimeTotal");
static_assert(offsetof(CTriggerLook, m_bTimeoutFired) == 0x820, "CTriggerLook::m_bTimeoutFired");
static_assert(offsetof(CTriggerLook, m_bUseVelocity) == 0x823, "CTriggerLook::m_bUseVelocity");
static_assert(offsetof(CTriggerLook, m_OnEndLook) == 0x880, "CTriggerLook::m_OnEndLook");
static_assert(sizeof(CTriggerLook) == 0x8a8, "CTriggerLook size");
