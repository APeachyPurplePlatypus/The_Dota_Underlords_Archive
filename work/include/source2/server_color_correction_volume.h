#pragma once
// src: RTTI (.?AVCColorCorrectionVolume@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CColorCorrectionVolume 0x908 [10 fields], base CBaseTrigger);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CColorCorrectionVolume header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

// ---- CColorCorrectionVolume (schema server.dll.json: sizeof 0x908, 10 fields, base CBaseTrigger) ----
class CColorCorrectionVolume : public CBaseTrigger {
public:
    CColorCorrectionVolume(); // server.dll:0x808d70
    bool PassesTriggerFilters(CBaseEntity* pOther); // slot 224, server.dll:0x8090f0
    void RecordEnterWeight(); // server.dll:0x809180 (94 B)
    void RecordExitWeight();  // server.dll:0x8091e0 (94 B)
    void ThinkFunc();         // server.dll:0x809240 (data description 0x808700)
    void InputEnable();       // server.dll:0x809440 (57 B)
    void InputDisable();      // server.dll:0x809480 (57 B)

    bool m_bEnabled;            // +0x7e0
    uint8_t m_nAlign7e1[3];     // +0x7e1..+0x7e4
    float m_MaxWeight;          // +0x7e4
    float m_FadeDuration;       // +0x7e8
    bool m_bStartDisabled;      // +0x7ec
    uint8_t m_nAlign7ed[3];     // +0x7ed..+0x7f0
    float m_Weight;             // +0x7f0
    char m_lookupFilename[260]; // +0x7f4..+0x8f8
    float m_LastEnterWeight;    // +0x8f8
    float m_LastEnterTime;      // +0x8fc
    float m_LastExitWeight;     // +0x900
    float m_LastExitTime;       // +0x904
};
static_assert(offsetof(CColorCorrectionVolume, m_bEnabled) == 0x7e0, "CColorCorrectionVolume::m_bEnabled");
static_assert(offsetof(CColorCorrectionVolume, m_Weight) == 0x7f0, "CColorCorrectionVolume::m_Weight");
static_assert(offsetof(CColorCorrectionVolume, m_lookupFilename) == 0x7f4, "CColorCorrectionVolume::m_lookupFilename");
static_assert(offsetof(CColorCorrectionVolume, m_LastEnterWeight) == 0x8f8, "CColorCorrectionVolume::m_LastEnterWeight");
static_assert(offsetof(CColorCorrectionVolume, m_LastExitTime) == 0x904, "CColorCorrectionVolume::m_LastExitTime");
static_assert(sizeof(CColorCorrectionVolume) == 0x908, "CColorCorrectionVolume size");
