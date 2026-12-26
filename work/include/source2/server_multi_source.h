#pragma once
// src: RTTI (.?AVCMultiSource@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CMultiSource 0x578 [5 fields], base CLogicalEntity);
//      reads server_entities.h read-only.
// Standalone Source 2 server CMultiSource header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

class IGlobalStateManager {
public:
    virtual void SetState(int32_t nIndex, uint8_t nState); // slot 0: called by CEnvGlobal::InputTurnOn (server.dll:0x881c55); name as in the public SDK (GlobalEntity_SetState)
    virtual void Gs1();
    virtual int32_t AddEntity(const char* pszGlobalName, const char* pszMapName, uint8_t nState); // slot 2 (+0x10): server.dll:0x881c81; public SDK GlobalEntity_Add
    virtual void Gs3();
    virtual int32_t GetIndex(const char* pszGlobalName); // slot 4 (+0x20)
    virtual uint8_t GetState(int32_t nIndex);            // slot 5 (+0x28)
    virtual void Gs6(); virtual void Gs7();
    virtual int32_t GetCounter(int32_t nIndex);               // slot 8 (+0x40): server.dll:0x882068; public SDK GlobalEntity_GetCounter
    virtual void SetCounter(int32_t nIndex, int32_t nCounter); // slot 9 (+0x48): server.dll:0x881ec7
    virtual int32_t AddToCounter(int32_t nIndex, int32_t nDelta); // slot 10 (+0x50): server.dll:0x881f96
};

extern IGlobalStateManager g_GlobalStateManager; // src: server.dll:0x11f8db0

// ---- CMultiSource (schema server.dll.json: sizeof 0x578, 5 fields, base CLogicalEntity) ----
class CMultiSource : public CLogicalEntity {
public:
    uint32_t GetHierarchyTransmitFlagsImpl(); // server.dll:0x882370 (95 B)
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) override; // slot 114: server.dll:0x882850 (420 B)
    bool IsTriggered(CBaseEntity* pActivator) override; // slot 100: server.dll:0x882a00 (129 B)

    CBaseHandle m_rgEntities[32];    // +0x440..+0x4c0
    int32_t m_rgTriggered[32];       // +0x4c0..+0x540
    CEntityOutput m_OnTrigger;       // +0x540..+0x568
    int32_t m_iTotal;                // +0x568
    uint32_t m_nAlign56c;            // +0x56c
    const char* m_globalstate;       // +0x570
};
static_assert(offsetof(CMultiSource, m_rgEntities) == 0x440, "CMultiSource::m_rgEntities");
static_assert(offsetof(CMultiSource, m_rgTriggered) == 0x4c0, "CMultiSource::m_rgTriggered");
static_assert(offsetof(CMultiSource, m_OnTrigger) == 0x540, "CMultiSource::m_OnTrigger");
static_assert(offsetof(CMultiSource, m_iTotal) == 0x568, "CMultiSource::m_iTotal");
static_assert(offsetof(CMultiSource, m_globalstate) == 0x570, "CMultiSource::m_globalstate");
static_assert(sizeof(CMultiSource) == 0x578, "CMultiSource size");
