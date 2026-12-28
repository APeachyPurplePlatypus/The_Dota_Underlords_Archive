#pragma once
// src: RTTI (.?AVCEnvTilt@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvTilt 0x450 [4 fields], base CPointEntity 0x440);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n",
//           "env_shake %s with \"Don't shake view\" spawnflag set without \"Shake physics\" or \"Shake ropes\" spawnflags set.\n");
//      imp (tier0.dll!Warning, tier0.dll!DevWarning);
//      reads server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CEnvTilt header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_jull_happyhour.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);
}
__declspec(dllimport) void DevWarning(const char* pMsg, ...);

namespace EnvTiltDetail {
void BaseEntitySpawn(CBaseEntity* pSelf, CEntityKeyValues* pKV);                     // src: server.dll:0x7d94a0
void EntitySetMoveType(CBaseEntity* pSelf, int32_t nMoveType, int32_t nMoveCollide); // src: server.dll:0x7d8f10
void EntityKVRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash);                    // src: server.dll:0xb38390
const char* EntityIdentityGetDebugName(CEntityIdentity* pIdentity);                  // src: server.dll:0xb155d0
} // namespace EnvTiltDetail

// src: server.dll:0x9896d0 (1,099 B); public Source SDK UTIL_ScreenTilt
void UTIL_ScreenTilt(CBaseEntity* pPlayer, QAngle angTilt, float flDuration, float flTiltTime, int32_t nCommand, bool bEaseInOut);

// ---- CEnvTilt (schema server.dll.json: sizeof 0x450, 4 fields, base CPointEntity 0x440) ----
class CEnvTilt : public CPointEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x833df0 (250 B)
    void ApplyTilt(int32_t nCommand);  // server.dll:0x833ef0 (592 B)

    float m_Duration;  // +0x440
    float m_Radius;    // +0x444
    float m_TiltTime;  // +0x448
    float m_stopTime;  // +0x44c
};
static_assert(offsetof(CEnvTilt, m_Duration) == 0x440, "CEnvTilt::m_Duration");
static_assert(offsetof(CEnvTilt, m_Radius) == 0x444, "CEnvTilt::m_Radius");
static_assert(offsetof(CEnvTilt, m_TiltTime) == 0x448, "CEnvTilt::m_TiltTime");
static_assert(offsetof(CEnvTilt, m_stopTime) == 0x44c, "CEnvTilt::m_stopTime");
static_assert(sizeof(CEnvTilt) == 0x450, "CEnvTilt size");
