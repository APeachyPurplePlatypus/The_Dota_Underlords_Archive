#pragma once
// src: RTTI (.?AVCTriggerLerpObject@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerLerpObject 0x880 [12 fields], base CBaseTrigger 0x7e0);
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_trigger.h & server_entities.h read-only.
// Standalone Source 2 server CTriggerLerpObject header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class ILerpPrecacher {
public:
    virtual void Lp0(); virtual void Lp1();
    virtual void AddParticleSystem(const char* pszName); // slot 2 (+0x10)
    virtual void Lp3(); virtual void Lp4();
    virtual bool IsComplete();                           // slot 5 (+0x28)
};

struct CLerpPrecacheContext {
    uint8_t m_Opaque00[0x10];     // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CEntityPrecacheContext prefix before m_pPrecacher (+0x10)
    ILerpPrecacher* m_pPrecacher; // +0x10
};
static_assert(offsetof(CLerpPrecacheContext, m_pPrecacher) == 0x10, "CLerpPrecacheContext::m_pPrecacher");

struct CLerpEntitySystem {
    void* m_pReserved00;          // +0x00
    ILerpPrecacher* m_pPrecacher; // +0x08
};
static_assert(offsetof(CLerpEntitySystem, m_pPrecacher) == 0x08, "CLerpEntitySystem::m_pPrecacher");

extern CLerpEntitySystem* g_pLerpEntitySystem; // src: server.dll:0x12538a0

void Server_LerpEntityInstancePrecache(CEntityInstance* pSelf, CLerpPrecacheContext* pCtx);                   // src: server.dll:0xb19690
void Server_LerpBaseModelPrecache(CBaseModelEntity* pSelf, CLerpPrecacheContext* pCtx, int32_t a, int32_t b); // src: server.dll:0x3abac0

// ---- CTriggerLerpObject (schema server.dll.json: sizeof 0x880, 12 fields, base CBaseTrigger 0x7e0) ----
class CTriggerLerpObject : public CBaseTrigger {
public:
    void Activate(int nActivateType) override; // slot 9, server.dll:0x985390 (606 B)
    void Precache(CLerpPrecacheContext* pCtx); // server.dll:0x9852e0 (176 B)

    CUtlSymbolLarge m_iszLerpTarget;         // +0x7e0
    CBaseHandle m_hLerpTarget;               // +0x7e8
    uint32_t m_nReserved7ec;                 // +0x7ec
    CUtlSymbolLarge m_iszLerpTargetAttachment; // +0x7f0
    uint8_t m_hLerpTargetAttachment;         // +0x7f8 schema type 0xf000000000000076 (attachment number); byte store in server.dll:0x9855de
    float m_flLerpDuration;                  // +0x7fc
    bool m_bLerpRestoreMoveType;             // +0x800
    bool m_bSingleLerpObject;                // +0x801
    uint8_t m_nAlign802[6];                  // +0x802..+0x808
    uint64_t m_OpaqueLerpingVec[3];          // +0x808..+0x820 // RULE-EXCEPTION: filler-member, opaque CUtlVector<lerpdata_t> storage
    const char* m_iszLerpEffect;             // +0x820
    const char* m_iszLerpSound;              // +0x828
    CEntityIOOutput m_OnLerpStarted;         // +0x830..+0x858
    CEntityIOOutput m_OnLerpFinished;        // +0x858..+0x880
};
static_assert(offsetof(CTriggerLerpObject, m_iszLerpEffect) == 0x820, "CTriggerLerpObject::m_iszLerpEffect");
static_assert(offsetof(CTriggerLerpObject, m_OnLerpStarted) == 0x830, "CTriggerLerpObject::m_OnLerpStarted");
static_assert(offsetof(CTriggerLerpObject, m_OnLerpFinished) == 0x858, "CTriggerLerpObject::m_OnLerpFinished");
static_assert(sizeof(CTriggerLerpObject) == 0x880, "CTriggerLerpObject size");
