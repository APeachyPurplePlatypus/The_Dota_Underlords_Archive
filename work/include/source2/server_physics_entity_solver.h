#pragma once
// src: RTTI .?AVCPhysicsEntitySolver@@ in server.dll; schema (work/schemas/server.dll.json); public Source SDK physics.cpp.
#include "server_entities.h"

// The entity that keeps two others from colliding until they have separated.
class CPhysicsEntitySolver : public CBaseEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x8bc9f0 (1011 B)
    void UpdateOnRemove() override;                          // slot 10, server.dll:0x8bcdf0

    CHandle<CBaseEntity> m_hMovingEntity;   // +0x440
    CHandle<CBaseEntity> m_hPhysicsBlocker; // +0x444
    float m_separationDuration;             // +0x448
    float m_cancelTime;                     // +0x44c
    int32_t m_savedCollisionGroup;          // +0x450
    uint64_t m_savedInteractsAsMask;        // +0x458
};
static_assert(offsetof(CPhysicsEntitySolver, m_hMovingEntity) == 0x440, "CPhysicsEntitySolver::m_hMovingEntity");
static_assert(offsetof(CPhysicsEntitySolver, m_savedInteractsAsMask) == 0x458, "CPhysicsEntitySolver::m_savedInteractsAsMask");
