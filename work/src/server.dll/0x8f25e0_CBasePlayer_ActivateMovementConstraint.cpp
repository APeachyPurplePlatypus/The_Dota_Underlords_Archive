// src: public Source SDK game/server/player.cpp CBasePlayer::ActivateMovementConstraint
//      (sets m_hConstraintEntity, m_vecConstraintCenter, m_flConstraintRadius,
//      m_flConstraintWidth, m_flConstraintSpeedFactor, m_bConstraintPastRadius).
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/entity_handle_parts.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBasePlayer, m_hConstraintEntity)
NETWORK_VAR_CHANGER(CBasePlayer, m_vecConstraintCenter)
NETWORK_VAR_CHANGER(CBasePlayer, m_flConstraintRadius)
NETWORK_VAR_CHANGER(CBasePlayer, m_flConstraintWidth)
NETWORK_VAR_CHANGER(CBasePlayer, m_flConstraintSpeedFactor)
NETWORK_VAR_CHANGER(CBasePlayer, m_bConstraintPastRadius)

template <class Changer, class Type>
inline const Type& SetNetworkVarRef(Type& var, const Type& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}

template <class Changer>
inline void SetNetworkVarHandle(CBaseHandle& var, const CBaseEntity* pEntity) {
    if (EntityInstanceFromHandle(g_pEntityList, var) != pEntity) {
        Changer::NetworkStateChanged(&var);
        SetHandlePartsFromEntity(var, pEntity);
    }
}

// server.dll:0x8f25e0 (514 B)
void BasePlayer_ActivateMovementConstraint(CBasePlayer* pPlayer, CBaseEntity* pEntity, const Vector& vecCenter, float flRadius, float flConstraintWidth, float flSpeedFactor) {
    SetNetworkVarHandle<CBasePlayer_NetworkVar_m_hConstraintEntity>(pPlayer->m_hConstraintEntity, pEntity);

    SetNetworkVarRef<CBasePlayer_NetworkVar_m_vecConstraintCenter>(pPlayer->m_vecConstraintCenter, vecCenter);
    SetNetworkVar<CBasePlayer_NetworkVar_m_flConstraintRadius>(pPlayer->m_flConstraintRadius, flRadius);
    SetNetworkVar<CBasePlayer_NetworkVar_m_flConstraintWidth>(pPlayer->m_flConstraintWidth, flConstraintWidth);
    SetNetworkVar<CBasePlayer_NetworkVar_m_flConstraintSpeedFactor>(pPlayer->m_flConstraintSpeedFactor, flSpeedFactor);
    SetNetworkVar<CBasePlayer_NetworkVar_m_bConstraintPastRadius>(pPlayer->m_bConstraintPastRadius, false);
}
