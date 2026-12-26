#pragma once
// src: RTTI (.?AVCTriggerDetectExplosion@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerDetectExplosion 0x840 [1 field: m_OnDetectedExplosion +0x818], base CBaseTrigger 0x7e0);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CTriggerDetectExplosion header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

class IExplosionEventSubscriber {
public:
    virtual ~IExplosionEventSubscriber();
    uint64_t m_nSubscriberState08;
    uint64_t m_nSubscriberState10;
    uint64_t m_nSubscriberState18;
    uint64_t m_nSubscriberState20;
    uint64_t m_nSubscriberState28;
    uint64_t m_nSubscriberState30;
};
static_assert(sizeof(IExplosionEventSubscriber) == 0x38, "IExplosionEventSubscriber size");

struct CExplosionEventCallback {
    void* m_pTarget;        // +0x00
    void (*m_pfnMethod)();  // +0x08
};
static_assert(sizeof(CExplosionEventCallback) == 0x10, "CExplosionEventCallback size");

class IExplosionEventDispatcher {
public:
    virtual void Ed0(); virtual void Ed1(); virtual void Ed2(); virtual void Ed3();
    virtual void Ed4(); virtual void Ed5(); virtual void Ed6(); virtual void Ed7();
    virtual void Ed8(); virtual void Ed9(); virtual void Ed10(); virtual void Ed11();
    virtual void AddListener(IExplosionEventSubscriber* pSub, const CExplosionEventCallback* pCb, void* pEventId, int32_t nPriority); // slot 12 (+0x60)
    virtual void RemoveListener(IExplosionEventSubscriber* pSub, const CExplosionEventCallback* pCb, void* pEventId);                    // slot 13 (+0x68)
};

extern IExplosionEventDispatcher* g_pExplosionEventDispatcher; // src: server.dll:0x12be0b0
extern void* g_pExplosionEventId;                              // src: server.dll:0x12bbdd8

void* Server_DetectExplosionGetTarget(CBaseEntity* pSelf);      // src: server.dll:0x0a21b0
void Server_DetectExplosionOnEvent();                           // src: server.dll:0x986dd0
void Server_DetectExplosionBaseSpawn(CBaseTrigger* pSelf);      // src: server.dll:0x96f490
void Server_DetectExplosionBaseUpdateOnRemove(CBaseEntity* p);  // src: server.dll:0x7d5ab0

// ---- CTriggerDetectExplosion (schema server.dll.json: sizeof 0x840, 1 field, base CBaseTrigger 0x7e0) ----
class CTriggerDetectExplosion : public CBaseTrigger, public IExplosionEventSubscriber {
public:
    void UpdateOnRemove(); // server.dll:0x986d70 (86 B)
    void Spawn();          // server.dll:0x986d10 (92 B)

    CEntityOutput m_OnDetectedExplosion; // +0x818..+0x840
};
static_assert(offsetof(CTriggerDetectExplosion, m_OnDetectedExplosion) == 0x818, "CTriggerDetectExplosion::m_OnDetectedExplosion");
static_assert(sizeof(CTriggerDetectExplosion) == 0x840, "CTriggerDetectExplosion size");
