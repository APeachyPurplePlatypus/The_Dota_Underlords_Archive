#pragma once
// src: RTTI CPhysExplosion; schema (work/schemas/server.dll.json: CPhysExplosion 0x490, base CPointEntity 0x440)
// Fields listed up to the last one used.
#include "../../../include/source2/server_multi_light_proxy.h"
#include "../../../include/source2/server_func_wall_toggle.h"

class CPhysExplosion : public CPointEntity {
public:
    bool m_bExplodeOnSpawn;            // +0x440 (schema span 4)
    int32_t m_damage;                  // +0x444
    uint64_t m_radius;                 // +0x448 (schema span 8)
    CUtlSymbolLarge m_targetEntityName;// +0x450
    float m_flInnerRadius;             // +0x458
    float m_flPushScale;               // +0x45c

    void Spawn(CEntityKeyValues* pKV); // server.dll:0x8d20b0
};
static_assert(offsetof(CPhysExplosion, m_radius) == 0x448, "m_radius");
static_assert(offsetof(CPhysExplosion, m_targetEntityName) == 0x450, "m_targetEntityName");
static_assert(offsetof(CPhysExplosion, m_flPushScale) == 0x45c, "m_flPushScale");
