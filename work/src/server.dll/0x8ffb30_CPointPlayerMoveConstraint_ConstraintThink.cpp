// src: public Source SDK 2013 game/server/point_playermoveconstraint.cpp CPointPlayerMoveConstraint::ConstraintThink, InputTurnOff;
//      schema CPointPlayerMoveConstraint
#define GAME_DLL
#include "source2/server_point_player_move_constraint.h"
#include "source2/entity_io.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/server_entity_think.h"
#include "source2/mathlib/vector_inlines.h"

void BasePlayer_DeactivateMovementConstraint(CBasePlayer* pPlayer); // server.dll:0x8f27f0

// server.dll:0x8ffa30 (249 B)
void CPointPlayerMoveConstraint::InputTurnOff(inputdata_t& inputdata) {
    int iCount = m_hConstrainedPlayers.Count();
    for (int i = 0; i < iCount; i++) {
        CBaseEntity* pEntity = static_cast<CBaseEntity*>(EntityInstanceFromHandle(g_pEntityList, m_hConstrainedPlayers[i]));
        if (pEntity && pEntity->IsPlayer()) {
            CBasePlayer* pPlayer = static_cast<CBasePlayer*>(pEntity);
            BasePlayer_DeactivateMovementConstraint(pPlayer);
        }
    }

    m_hConstrainedPlayers.Purge();
}

// server.dll:0x8ffb30 (628 B)
void CPointPlayerMoveConstraint::ConstraintThink() {
    // Look for players that have left the constraint.
    for (int i = m_hConstrainedPlayers.Count() - 1; i >= 0; i--) {
        CBaseEntity* pEntity = static_cast<CBaseEntity*>(EntityInstanceFromHandle(g_pEntityList, m_hConstrainedPlayers[i]));
        if (pEntity && pEntity->IsPlayer()) {
            CBasePlayer* pPlayer = static_cast<CBasePlayer*>(pEntity);
            float flDistanceSqr = (pPlayer->m_pGameSceneNode->GetAbsOrigin() - m_pGameSceneNode->GetAbsOrigin()).LengthSqr();
            if (flDistanceSqr > m_flRadiusSquared) {
                BasePlayer_DeactivateMovementConstraint(pPlayer);
                m_hConstrainedPlayers.Remove(i);

                m_OnConstraintBroken.FireOutput(this, pPlayer);
            }
        }
    }

    // Keep thinking only while players are left.
    if (m_hConstrainedPlayers.Count()) {
        Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());
    }
}
