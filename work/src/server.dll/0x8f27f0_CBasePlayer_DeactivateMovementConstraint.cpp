// src: public Source SDK game/server/player.cpp CBasePlayer::DeactivateMovementConstraint
//      (clears m_hConstraintEntity, resets m_flConstraintRadius to 0 and m_vecConstraintCenter to vec3_origin).
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBasePlayer, m_hConstraintEntity)
NETWORK_VAR_CHANGER(CBasePlayer, m_flConstraintRadius)
NETWORK_VAR_CHANGER(CBasePlayer, m_vecConstraintCenter)

template <class Changer, class Type>
inline const Type& SetNetworkVarRef(Type& var, const Type& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}

// server.dll:0x8f27f0 (284 B)
void BasePlayer_DeactivateMovementConstraint(CBasePlayer* pPlayer) {
    if (EntityInstanceFromHandle(g_pEntityList, pPlayer->m_hConstraintEntity) != nullptr) {
        SetNetworkVar<CBasePlayer_NetworkVar_m_hConstraintEntity>(pPlayer->m_hConstraintEntity.m_Index, 0xffffffffu);
    }

    SetNetworkVar<CBasePlayer_NetworkVar_m_flConstraintRadius>(pPlayer->m_flConstraintRadius, 0.0f);
    SetNetworkVarRef<CBasePlayer_NetworkVar_m_vecConstraintCenter>(pPlayer->m_vecConstraintCenter, vec3_origin);
}
