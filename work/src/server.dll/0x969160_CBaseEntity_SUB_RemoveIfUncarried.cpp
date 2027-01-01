#include "source2/server_physics_object.h"
#include "source2/server_curtime.h"
#include "source2/mathlib_vecmat.h"
#include "source2/server_engine_dac_concommands.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_iHealth)

// src: str - CBaseEntity function table, server.dll:0x7d4bfd.
void CBaseEntity::SUB_RemoveIfUncarried() {
    constexpr unsigned FVPHYSICS_PLAYER_HELD = 1u << 2;
    constexpr float minRetrySeconds = 5.0f;
    constexpr float maxRetrySeconds = 10.0f;

    IPhysicsObjectBody* body = VPhysicsGetObject(this);
    if (body && (body->GetGameFlags() & FVPHYSICS_PLAYER_HELD)) {
        SetThink(&CBaseEntity::SUB_RemoveIfUncarried, 0.0f, CUtlStringToken(), nullptr);
        SetNextThink(CurTime() + RandomFloat(minRetrySeconds, maxRetrySeconds), CUtlStringToken());
        return;
    }

    if (m_iHealth > 0) {
        SetNetworkVar<CBaseEntity_NetworkVar_m_iHealth>(m_iHealth, 0);
        DevWarning(2, "SUB_Remove called on entity with health > 0\n");
    }
    ServerEngineCmdDetail::RemoveServerEntity(g_pEntitySystem, this);
}
