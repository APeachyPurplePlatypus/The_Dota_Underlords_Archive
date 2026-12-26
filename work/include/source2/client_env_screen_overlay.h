#pragma once
// src: schema (work/schemas/client.dll.json: C_EnvScreenOverlay sizeof 0x568 [9 fields])
//      RTTI (.?AVC_EnvScreenOverlay@@ in client.dll:0x7f5d30)
// Canonical Source 2 C_EnvScreenOverlay header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"

class IScreenOverlayEngineTime {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual float GetLastTimeStamp(); // slot 23 (+0xb8)
};

extern IScreenOverlayEngineTime* g_pScreenOverlayEngineTime; // src: client.dll:0x118e828
extern bool ScreenOverlay_PreDataChangeEvent(C_BaseEntity* pEnt, int32_t nUpdateType, uint64_t* pEventRef); // src: client.dll:0x81c820

class C_EnvScreenOverlay : public C_BaseEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    CUtlSymbolLarge m_iszOverlayNames[10]; // +0x4d8..+0x528
    float m_flOverlayTimes[10];            // +0x528..+0x550
    float m_flStartTime = 0.0f;                   // +0x550
    int32_t m_iDesiredOverlay = 0;             // +0x554
    bool m_bIsActive = false;                      // +0x558
    bool m_bWasActive;                     // +0x559 (schema span 3 B)
    int32_t m_iCachedDesiredOverlay;       // +0x55c
    int32_t m_iCurrentOverlay;             // +0x560
    float m_flCurrentOverlayTime;          // +0x564

    void PreDataUpdate(int32_t nUpdateType); // src: client.dll:0x7f5d30
};
static_assert(offsetof(C_EnvScreenOverlay, m_iszOverlayNames) == 0x4d8, "C_EnvScreenOverlay::m_iszOverlayNames");
static_assert(offsetof(C_EnvScreenOverlay, m_bIsActive) == 0x558, "C_EnvScreenOverlay::m_bIsActive");
static_assert(offsetof(C_EnvScreenOverlay, m_bWasActive) == 0x559, "C_EnvScreenOverlay::m_bWasActive");
static_assert(sizeof(C_EnvScreenOverlay) == 0x568, "C_EnvScreenOverlay size");
