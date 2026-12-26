#pragma once
// src: RTTI (.?AVCPhysicsPushedEntities@@ in server.dll; vtable slots 0x8b40f0, 0x8b41c0, 0x8b4240);
//      Source SDK physics_main.cpp lineage (class collecting entities moved by MOVETYPE_PUSH pushers).
// Slot evidence: 0x8b40f0 resets m_nBlocker and walks m_rgMoved with a rotating push move and a root entity,
// 0x8b41c0 walks m_rgMoved with one Vector push, 0x8b4240 asks the pushed entity IsPlayer() first.

#include "w175_gametrace.h"

struct RotatingPushMove_t;

class CPhysicsPushedEntities {
public:
    struct PhysicsPusherInfo_t;

    struct PhysicsPushedInfo_t {
        CBaseEntity* m_pEntity;     // +0x00
        Vector m_vecStartAbsOrigin; // +0x08
        trace_t m_Trace;            // +0x18
        bool m_bBlocked;            // +0xd0
        bool m_bPusherIsGround;     // +0xd1
    };

    virtual bool SpeculativelyCheckRotPush(const RotatingPushMove_t& rotPushMove, CBaseEntity* pRoot); // src: server.dll:0x8b40f0
    virtual bool SpeculativelyCheckLinearPush(const Vector& vecAbsPush);                              // src: server.dll:0x8b41c0
    virtual void FinishRotPushedEntity(CBaseEntity* pPushedEntity, const RotatingPushMove_t& rotPushMove); // src: server.dll:0x8b4240

    void AddEntity(CBaseEntity* ent); // src: server.dll:0x8b32b0

    CUtlVector<PhysicsPusherInfo_t> m_rgPusher; // +0x08
    CUtlVector<PhysicsPushedInfo_t> m_rgMoved;  // +0x20
    int m_nBlocker;                             // +0x38 (-1 at the start of each speculative check)
};
static_assert(sizeof(CPhysicsPushedEntities::PhysicsPushedInfo_t) == 0xd8, "PhysicsPushedInfo_t size");
static_assert(offsetof(CPhysicsPushedEntities, m_rgMoved) == 0x20, "CPhysicsPushedEntities::m_rgMoved");
static_assert(offsetof(CPhysicsPushedEntities, m_nBlocker) == 0x38, "CPhysicsPushedEntities::m_nBlocker");
