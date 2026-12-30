#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_dac_combat_handlers.h"
#include "source2/client_game_particle_manager.h"

// src: guess - queued particle messages use the derived message vtable at client.dll:0xe42c38.
class CGameParticleQueuedMessage : public CUserMsg_ParticleManager {
public:
    // src: usermessages.pb.cc, CUserMsg_ParticleManager::CopyFrom (inlined in the client).
    void Assign(const CUserMsg_ParticleManager& message) {
        if (&message == this)
            return;
        CUserMsg_ParticleManager::Clear();
        MergeFrom(message);
    }
};
static_assert(sizeof(CGameParticleQueuedMessage) == 0xc8, "particle message stride");

template <> int CUtlVector<CGameParticleQueuedMessage>::AddToTail(); // client.dll:0x6d5440
extern CGameParticleManager* g_pGameParticleManager; // client.dll:0x10b2e88

// src: guess - CDACCS_Combat slot 9 queues particle events up to three ticks late.
void CDACCS_Combat::OnParticleEvent(const DACCombatEventContext_t<CUserMsg_ParticleManager>& context) {
    constexpr float maxDelayTicks = 3.0f;
    if (context.m_flElapsed <= maxDelayTicks * g_pClientGlobalVars->m_flTickInterval) {
        auto& pending = g_pGameParticleManager->m_PendingParticles;
        const auto& message = *context.m_pDetails;
        pending.AddToTailGetPtr()->Assign(message);
    }
}
