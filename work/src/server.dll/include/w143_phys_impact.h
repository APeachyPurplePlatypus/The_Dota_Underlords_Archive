#pragma once
// src: RTTI CPhysImpact; schema (0x450, base CPointEntity 0x440)
// Own header (the shared headers are frozen); helper declarations follow work/include/source2/server_env_tilt.h.
#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_dac_modifier_jull_happyhour.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

namespace PhysImpactDetail {
void BaseEntitySpawn(CBaseEntity* pSelf, CEntityKeyValues* pKV);                     // src: server.dll:0x7d94a0
void EntitySetMoveType(CBaseEntity* pSelf, int32_t nMoveType, int32_t nMoveCollide); // src: server.dll:0x7d8f10
void EntityKVRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash);                    // src: server.dll:0xb38390
} // namespace PhysImpactDetail

class CPhysImpact : public CPointEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x8d3880
    void PointAtEntity();              // server.dll:0x8d3960

    float m_damage;                    // +0x440 (schema types it uint32_t, spawn compares it as float)
    float m_distance;                  // +0x444
    CUtlSymbolLarge m_directionEntityName; // +0x448
};
static_assert(offsetof(CPhysImpact, m_distance) == 0x444, "CPhysImpact::m_distance");
static_assert(offsetof(CPhysImpact, m_directionEntityName) == 0x448, "CPhysImpact::m_directionEntityName");
static_assert(sizeof(CPhysImpact) == 0x450, "CPhysImpact size");
