#pragma once
// src: RTTI (.?AVCPointHMDAnchor@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPointHMDAnchor 0x450 [3 fields], base CPointEntity 0x440);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPointHMDAnchor header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "tier1/utldelegate.h"

// src: RTTI IGameEventSystem vtable slot 12 (+0x60) / slot 13 (+0x68), server.dll:0x12be0b0
class IRotateAnchorEventSystem {
public:
    virtual void Ev00(); virtual void Ev01(); virtual void Ev02(); virtual void Ev03();
    virtual void Ev04(); virtual void Ev05(); virtual void Ev06(); virtual void Ev07();
    virtual void Ev08(); virtual void Ev09(); virtual void Ev10(); virtual void Ev11();
    virtual void RegisterListener(int32_t nSplitScreenSlot, CUtlDelegate<void(void*)> callback, void* pEventType, int32_t nPriority); // slot 12 (+0x60)
    virtual void UnregisterListener(int32_t nSplitScreenSlot, CUtlDelegate<void(void*)> callback, void* pEventType);                  // slot 13 (+0x68)
};

extern IRotateAnchorEventSystem* g_pRotateAnchorEventSystem; // src: server.dll:0x12be0b0 (IGameEventSystem)
extern void* g_pRotateAnchorEvent;                           // src: server.dll:0x12b8b60 (CM_RotateAnchor, msg 285)
void HMDAnchor_BaseUpdateOnRemove(CBaseEntity* pSelf);       // src: server.dll:0x7d5ab0 (CBaseEntity::UpdateOnRemove)

struct INetworkMessageInternal;
extern INetworkMessageInternal* g_pHMDAnchorEvent; // src: server.dll:0x12b8b60
void BaseEntityUpdateOnRemove(CBaseEntity* pSelf); // src: server.dll:0x7d5ab0
void BaseEntityActivate(CBaseEntity* pSelf, int nActivateType); // src: server.dll:0x7d06f0

// ---- CPointHMDAnchor (schema server.dll.json: sizeof 0x450, 3 fields, base CPointEntity 0x440) ----
class CPointHMDAnchor : public CPointEntity {
public:
    void Activate(int nActivateType); // slot 9, server.dll:0x8fe620
    void UpdateOnRemove(); // slot 10, server.dll:0x8fe670
    void OnAnchorEvent(const void* pMessage); // src: guess - callback at server.dll:0x8fe740

    uint32_t GetHierarchyTransmitFlags() override; // server.dll:0x8fe6c0 (114 B)

    void OnRotateAnchor(void* pEvent); // src: guess - CM_RotateAnchor (msg 285) handler at server.dll:0x8fe740

    bool m_bDisabled;         // +0x440
    float m_flEnableTime;     // +0x444
    int32_t m_nPlayerIndex;   // +0x448
    uint32_t m_nTailPad44c;   // +0x44c
};
static_assert(offsetof(CPointHMDAnchor, m_bDisabled) == 0x440, "CPointHMDAnchor::m_bDisabled");
static_assert(offsetof(CPointHMDAnchor, m_flEnableTime) == 0x444, "CPointHMDAnchor::m_flEnableTime");
static_assert(offsetof(CPointHMDAnchor, m_nPlayerIndex) == 0x448, "CPointHMDAnchor::m_nPlayerIndex");
static_assert(sizeof(CPointHMDAnchor) == 0x450, "CPointHMDAnchor size");

// ---- CPointHMDAnchorOverride (schema server.dll.json: sizeof 0x450, no fields of its own, base CPointHMDAnchor) ----
class CPointHMDAnchorOverride : public CPointHMDAnchor {
public:
    void Activate(int nActivateType); // slot 9, server.dll:0x8fef60

    static CBaseHandle s_hOverride; // src: server.dll:0x11f9cd8 (the last activated override); guess: name
};
static_assert(sizeof(CPointHMDAnchorOverride) == 0x450, "CPointHMDAnchorOverride size");
