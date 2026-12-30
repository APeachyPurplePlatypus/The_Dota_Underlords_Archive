#pragma once
// src: RTTI (.?AVCTriggerPhysics@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerPhysics 0x840 [13 fields], base CBaseTrigger);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CTriggerPhysics header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

#include "server_motion_event.h" // IMotionEvent (CTriggerPhysics vtable 0xf864e0 at +0x7e0)
typedef IMotionEvent ITriggerPhysicsMotionEvent; // older spelling of this header

class ITriggerPhysicsController {
public:
    virtual void Tc0();
    virtual void SetEventHandler(ITriggerPhysicsMotionEvent* pHandler); // slot 1 (+0x08)
};

class ITriggerPhysicsEnv {
public:
    virtual void Te00(); virtual void Te01(); virtual void Te02(); virtual void Te03(); virtual void Te04();
    virtual void Te05(); virtual void Te06(); virtual void Te07(); virtual void Te08(); virtual void Te09();
    virtual void DestroyMotionController(ITriggerPhysicsController* pController); // slot 10 (+0x50)
};

struct CTriggerPhysicsWorld {
    void* m_pReserved00;       // +0x00
    ITriggerPhysicsEnv* m_pEnv; // +0x08
};
static_assert(offsetof(CTriggerPhysicsWorld, m_pEnv) == 0x08, "CTriggerPhysicsWorld::m_pEnv");

extern void* g_pTriggerPhysicsMgr; // src: server.dll:0x125e688

CTriggerPhysicsWorld* Server_TriggerPhysGetWorld(void* pMgr, int32_t nWorldId, uint32_t nSpawnGroup); // src: server.dll:0x3f7e90
void Server_TriggerPhysBaseUpdateOnRemove(CBaseEntity* pSelf);                                        // src: server.dll:0x7d5ab0

// ---- CTriggerPhysics (schema server.dll.json: sizeof 0x840, 13 fields, base CBaseTrigger + IMotionEvent) ----
class CTriggerPhysics : public CBaseTrigger, public IMotionEvent {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void UpdateOnRemove(); // server.dll:0x983c50 (93 B)
    void OnRestore() override; // slot 17, server.dll:0x983cb0 (52 B)
    simresult_e Simulate(IPhysicsMotionController* pController, IPhysicsObjectBody* pObject, float deltaTime, Vector& linear, Vector& angular) override; // IMotionEvent slot 0, server.dll:0x984450 (1155 B)

    ITriggerPhysicsController* m_pController = nullptr; // +0x7e8 (null from the inline constructor in the schema class ops 0x9883e0)
    float m_gravityScale;                     // +0x7f0
    float m_linearLimit;                      // +0x7f4
    float m_linearDamping;                    // +0x7f8
    float m_angularLimit;                     // +0x7fc
    float m_angularDamping;                   // +0x800
    float m_linearForce;                      // +0x804
    float m_flFrequency;                      // +0x808
    float m_flDampingRatio;                   // +0x80c
    Vector m_vecLinearForcePointAt;           // +0x810..+0x81c
    bool m_bCollapseToForcePoint;             // +0x81c
    uint8_t m_nAlign81d[3];                   // +0x81d..+0x820
    Vector m_vecLinearForcePointAtWorld;      // +0x820..+0x82c
    Vector m_vecLinearForceDirection;         // +0x82c..+0x838
    bool m_bConvertToDebrisWhenPossible;      // +0x838
    uint8_t m_nAlign839[7];                   // +0x839..+0x840
};
static_assert(offsetof(CTriggerPhysics, m_pController) == 0x7e8, "CTriggerPhysics::m_pController");
static_assert(offsetof(CTriggerPhysics, m_gravityScale) == 0x7f0, "CTriggerPhysics::m_gravityScale");
static_assert(offsetof(CTriggerPhysics, m_vecLinearForcePointAt) == 0x810, "CTriggerPhysics::m_vecLinearForcePointAt");
static_assert(offsetof(CTriggerPhysics, m_vecLinearForcePointAtWorld) == 0x820, "CTriggerPhysics::m_vecLinearForcePointAtWorld");
static_assert(offsetof(CTriggerPhysics, m_vecLinearForceDirection) == 0x82c, "CTriggerPhysics::m_vecLinearForceDirection");
static_assert(offsetof(CTriggerPhysics, m_bConvertToDebrisWhenPossible) == 0x838, "CTriggerPhysics::m_bConvertToDebrisWhenPossible");
static_assert(sizeof(CTriggerPhysics) == 0x840, "CTriggerPhysics size");
