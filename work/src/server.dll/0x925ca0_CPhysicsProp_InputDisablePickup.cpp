#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_physics_object.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_spawnflags)

// src: str - CPhysicsProp data description at server.dll:0x9231c0, "DisablePickup".
void CPhysicsProp::InputDisablePickup(inputdata_t&)
{
    constexpr uint16_t noPlayerPickup = 0x80;
    constexpr uint32_t preventPickup = 1u << 9;

    if (IPhysicsObjectBody* body = VPhysicsGetObject(this)) {
        const uint16_t flags = static_cast<uint16_t>(body->GetGameFlags() | noPlayerPickup);
        body->SetGameFlags(flags);
    }

    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(m_spawnflags, m_spawnflags | preventPickup);
}
