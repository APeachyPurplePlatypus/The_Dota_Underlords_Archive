// src: RTTI (.?AVCPhysicsPushedEntities@@, vtable server.dll:0xf480c0); public Source SDK game/shared/physics_shared.h
//      (CPhysicsPushedEntities constructor initializing m_rgPusher(8, 8), m_rgMoved(32, 32), m_flRootPusherStartLocalTime = -1.0f).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_gamemovement.h"

struct PhysicsPusherInfo_t {
    CBaseEntity* m_pEntity; // +0x00
    int m_nXVector;         // +0x08
    int m_nYVector;         // +0x0c
    int m_nZVector;         // +0x10
    int m_nMoveType;        // +0x14
};
static_assert(sizeof(PhysicsPusherInfo_t) == 0x18, "PhysicsPusherInfo_t size");

struct PhysicsPushedInfo_t {
    CBaseEntity* m_pEntity;   // +0x00
    Vector m_vecBlocked;      // +0x08
    bool m_bPusherIsGround;   // +0x14
    CGameTrace m_Trace;       // +0x18
    int m_nPusherIndex;       // +0xd0
    int m_nFlags;             // +0xd4
};
static_assert(sizeof(PhysicsPushedInfo_t) == 0xd8, "PhysicsPushedInfo_t size");

class CPhysicsPushedEntities {
public:
    virtual ~CPhysicsPushedEntities() {}

    CPhysicsPushedEntities() : m_rgPusher(8, 8), m_rgMoved(32, 32) {
        m_flRootPusherStartLocalTime = -1.0f;
    }

    CUtlVector<PhysicsPusherInfo_t> m_rgPusher; // +0x08
    CUtlVector<PhysicsPushedInfo_t> m_rgMoved;  // +0x20
    int m_nBlocker;                             // +0x38
    bool m_bIsUnblockableByPlayer;              // +0x3c
    Vector m_rootPusherStartLocalOrigin;        // +0x40
    QAngle m_rootPusherStartLocalAngles;        // +0x4c
    int m_nRootPusherStartLocalTick;            // +0x58
    float m_flRootPusherStartLocalTime;         // +0x5c
};
static_assert(offsetof(CPhysicsPushedEntities, m_rgPusher) == 0x08, "CPhysicsPushedEntities::m_rgPusher");
static_assert(offsetof(CPhysicsPushedEntities, m_rgMoved) == 0x20, "CPhysicsPushedEntities::m_rgMoved");
static_assert(offsetof(CPhysicsPushedEntities, m_flRootPusherStartLocalTime) == 0x5c, "CPhysicsPushedEntities::m_flRootPusherStartLocalTime");

// server.dll:0x0799c0 (160 B) — dynamic initializer for s_PushedEntities
static CPhysicsPushedEntities s_PushedEntities;
