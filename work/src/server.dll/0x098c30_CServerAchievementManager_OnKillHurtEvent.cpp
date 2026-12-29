// src: RTTI (.?AVCServerAchievementManager@@ in server.dll);
//      Source SDK 2013 game/shared/achievementmgr.cpp (CAchievementMgr::OnKillEvent) & baseachievement.h (Event_EntityKilled);
//      str ("entity_killed", "entity_hurt" in CServerAchievementManager::Init).
// Reconstructed Source 2 server CServerAchievementManager::OnKillEvent (server.dll:0x098c30, 615 B, 5 chunks)
// and CServerAchievementManager::OnHurtEvent (server.dll:0x098ea0, 631 B, 5 chunks).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_base_achievement.h"
#include "source2/server_achievements.h"
#include "source2/entity_identity_match.h"

// server.dll:0x098c30 (615 B, 5 chunks: 0x098c30, 0x098c4a, 0x098c99, 0x098e87, 0x098e96)
void CServerAchievementManager::OnKillEvent(CBaseEntity* pVictim, CBaseEntity* pAttacker, CBaseEntity* pInflictor, IGameEvent* event) {
    if (!pVictim) {
        return;
    }

    FOR_EACH_MAP(m_mapAchievement, iPlayer) {
        for (int i = 0; i < m_mapAchievement[iPlayer]->m_vecKillEventListeners.Count(); i++) {
            CBaseAchievement* pAchievement = m_mapAchievement[iPlayer]->m_vecKillEventListeners[i];
            if (!pAchievement->IsActive()) {
                continue;
            }
            if (pAchievement->m_pVictimClassNameFilter && !IdentityClassMatches(pVictim->m_pEntity, pAchievement->m_pVictimClassNameFilter)) {
                continue;
            }
            if (pAchievement->m_pInflictorClassNameFilter && (!pInflictor || !IdentityClassMatches(pInflictor->m_pEntity, pAchievement->m_pInflictorClassNameFilter))) {
                continue;
            }
            if (pAchievement->m_pAttackerClassNameFilter && (!pAttacker || !IdentityClassMatches(pAttacker->m_pEntity, pAchievement->m_pAttackerClassNameFilter))) {
                continue;
            }
            if (pAchievement->m_pInflictorEntityNameFilter && (!pInflictor || !IdentityNameMatches(pInflictor->m_pEntity, pAchievement->m_pInflictorEntityNameFilter))) {
                continue;
            }
            pAchievement->Event_EntityKilled(pVictim, pAttacker, pInflictor, event);
        }
    }
}

// src: guess - hurt-event counterpart to OnKillEvent (slot 42 +0x150), dispatching m_vecHurtEventListeners to Event_EntityHurt.
// server.dll:0x098ea0 (631 B, 5 chunks: 0x098ea0, 0x098eba, 0x098f09, 0x099107, 0x099116)
void CServerAchievementManager::OnHurtEvent(CBaseEntity* pVictim, CBaseEntity* pAttacker, CBaseEntity* pInflictor, IGameEvent* event) {
    if (!pVictim) {
        return;
    }

    FOR_EACH_MAP(m_mapAchievement, iPlayer) {
        for (int i = 0; i < m_mapAchievement[iPlayer]->m_vecHurtEventListeners.Count(); i++) {
            CBaseAchievement* pAchievement = m_mapAchievement[iPlayer]->m_vecHurtEventListeners[i];
            if (!pAchievement->IsActive()) {
                continue;
            }
            if (pAchievement->m_pVictimClassNameFilter && !IdentityClassMatches(pVictim->m_pEntity, pAchievement->m_pVictimClassNameFilter)) {
                continue;
            }
            if (pAchievement->m_pInflictorClassNameFilter && (!pInflictor || !IdentityClassMatches(pInflictor->m_pEntity, pAchievement->m_pInflictorClassNameFilter))) {
                continue;
            }
            if (pAchievement->m_pAttackerClassNameFilter && (!pAttacker || !IdentityClassMatches(pAttacker->m_pEntity, pAchievement->m_pAttackerClassNameFilter))) {
                continue;
            }
            if (pAchievement->m_pInflictorEntityNameFilter && (!pInflictor || !IdentityNameMatches(pInflictor->m_pEntity, pAchievement->m_pInflictorEntityNameFilter))) {
                continue;
            }
            pAchievement->Event_EntityHurt(pVictim, pAttacker, pInflictor, event);
        }
    }
}
