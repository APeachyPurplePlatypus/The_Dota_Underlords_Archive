// src: RTTI CDAC_ParticleManager slot 9, server.dll:0x2ccb50
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_dac_particlemgr.h"
#include "source2/server_dac_combat_gesture.h"
#include "../../protos/gen/usermessages.pb.h"

// src: guess - 0x114dde0 enables tracking GAME_PARTICLE_MANAGER_EVENT_UPDATE events.
extern bool g_bTrackParticleUpdates;

// src: server.dll:0x1f4550, out-of-line insertion of an event pointer and a boolean.
template<> int CUtlHashMap<CMsgCombatEvent*, bool>::Insert(CMsgCombatEvent* const& key, const bool& insert);

// src: guess - copy the particle event payload, preserving self-assignment.
static void CopyParticleDetails(CMsgCombatEvent* pEvent, CUserMsg_ParticleManager* pMsg)
{
    CUserMsg_ParticleManager* pDetails = pEvent->mutable_details_particle_event();
    if (pMsg != pDetails) {
        pDetails->Clear();
        pDetails->MergeFrom(*pMsg);
    }
}

// src: guess - record particle messages, optionally indexing updates for later processing.
void CDAC_ParticleManager::SendParticleManagerMessage(IRecipientFilter* pFilter, CUserMsg_ParticleManager* pMsg)
{
    if (pMsg->type() == GAME_PARTICLE_MANAGER_EVENT_UPDATE && g_bTrackParticleUpdates) {
        CDACGameRules* pRules = g_pDACGameRules;
        if (pRules->m_pRoundCombat) {
            CMsgCombatEvent* pEvent = pRules->m_pRoundCombat->add_events();
            pEvent->set_event_time((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) - 10000.0f);
            CopyParticleDetails(pEvent, pMsg);
            pRules->m_mapParticleUpdates.Insert(pEvent, false);
        }
    } else if (g_pDACGameRules->m_pRoundCombat) {
        CMsgCombatEvent* pEvent = g_pDACGameRules->m_pRoundCombat->add_events();
        pEvent->set_event_time((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) - 10000.0f);
        CopyParticleDetails(pEvent, pMsg);
    }
}
