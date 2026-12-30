#pragma once
// src: RTTI (.?AVCTriggerImpact@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerImpact 0x840 [4 fields], base CTriggerMultiple -> CBaseTrigger);
//      str ("Magnitude: %3.2f");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CTriggerImpact header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"
#include "entity_output_vector.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
}

int32_t Server_TriggerImpactBaseDrawOverlays(CBaseTrigger* pSelf, uint64_t nOverlayBits, uint32_t nFlags); // src: server.dll:0x96f670

// ---- CTriggerImpact (schema server.dll.json: sizeof 0x840, 4 fields, base CTriggerMultiple) ----
class CTriggerImpact : public CBaseTrigger {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;               // slot 7: server.dll:0x9812a0 (205 B)
    void StartTouch(CBaseEntity* pOther) override;                         // slot 117: server.dll:0x9814e0 (744 B)
    int32_t DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags); // server.dll:0x981800 (181 B)
    void InputImpact(inputdata_t& inputdata);                              // server.dll:0x981370 (data description 0x980ed0)

    CEntityIOOutput m_OnTrigger;     // +0x7e0..+0x808 (CTriggerMultiple field)
    float m_flMagnitude;             // +0x808
    float m_flNoise;                 // +0x80c
    float m_flViewkick;              // +0x810
    uint32_t m_nAlign814;            // +0x814
    CEntityOutputTemplate<Vector> m_pOutputForce; // +0x818..+0x840
};
static_assert(offsetof(CTriggerImpact, m_flMagnitude) == 0x808, "CTriggerImpact::m_flMagnitude");
static_assert(offsetof(CTriggerImpact, m_flNoise) == 0x80c, "CTriggerImpact::m_flNoise");
static_assert(offsetof(CTriggerImpact, m_flViewkick) == 0x810, "CTriggerImpact::m_flViewkick");
static_assert(offsetof(CTriggerImpact, m_pOutputForce) == 0x818, "CTriggerImpact::m_pOutputForce");
static_assert(sizeof(CTriggerImpact) == 0x840, "CTriggerImpact size");
