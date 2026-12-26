#pragma once
// src: RTTI (.?AVCTriggerProximity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerProximity 0x820 [5 fields], base CBaseTrigger);
//      str ("TriggerProximity - Missing measure target or measure target with no origin!\n");
//      imp (tier0.dll!Warning);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CTriggerProximity header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class CProximityByNameIterator {
public:
    CProximityByNameIterator(
        CBaseEntity* pStart,
        const char* const* ppName,
        CBaseEntity* pSearchingEnt,
        CBaseEntity* pActivator,
        CBaseEntity* pCaller,
        void* pExtra,
        int32_t nFlags); // src: server.dll:0xb1ca70
    CBaseEntity* Next(); // src: server.dll:0xb2a500

    uint64_t m_aIterFields[8]; // +0x00..+0x40
};
static_assert(sizeof(CProximityByNameIterator) == 0x40, "CProximityByNameIterator size");

void Server_TriggerProxBaseActivate(CBaseEntity* pSelf, int nActivateType);                    // src: server.dll:0x96f490
void Server_TriggerProxBaseEndTouch(CBaseEntity* pSelf, CBaseEntity* pOther); // src: server.dll:0x970360

// ---- CTriggerProximity (schema server.dll.json: sizeof 0x820, 5 fields, base CBaseTrigger) ----
class CTriggerProximity : public CBaseTrigger {
public:
    // slots 210..214 are CBaseModelEntity's (server_entities.h)
    virtual void TpSlot215();
    virtual void TpSlot216(); virtual void TpSlot217(); virtual void TpSlot218(); virtual void TpSlot219();
    virtual void TpSlot220(); virtual void TpSlot221(); virtual void TpSlot222(); virtual void TpSlot223();
    virtual bool PassesTriggerFilters(CBaseEntity* pOther); // slot 224 (+0x700)

    void Activate(int nActivateType) override; // slot 9; server.dll:0x980980 (256 B)
    void EndTouch(CBaseEntity* pOther);   // server.dll:0x980b20 (104 B)

    CBaseHandle m_hMeasureTarget;            // +0x7e0
    uint32_t m_nAlign7e4;                    // +0x7e4
    const char* m_iszMeasureTarget;          // +0x7e8
    float m_fRadius;                         // +0x7f0
    int32_t m_nTouchers;                     // +0x7f4
    CTriggerIOOutput m_NearestEntityDistance;// +0x7f8..+0x820
};
static_assert(offsetof(CTriggerProximity, m_hMeasureTarget) == 0x7e0, "CTriggerProximity::m_hMeasureTarget");
static_assert(offsetof(CTriggerProximity, m_iszMeasureTarget) == 0x7e8, "CTriggerProximity::m_iszMeasureTarget");
static_assert(offsetof(CTriggerProximity, m_fRadius) == 0x7f0, "CTriggerProximity::m_fRadius");
static_assert(offsetof(CTriggerProximity, m_nTouchers) == 0x7f4, "CTriggerProximity::m_nTouchers");
static_assert(offsetof(CTriggerProximity, m_NearestEntityDistance) == 0x7f8, "CTriggerProximity::m_NearestEntityDistance");
static_assert(sizeof(CTriggerProximity) == 0x820, "CTriggerProximity size");
