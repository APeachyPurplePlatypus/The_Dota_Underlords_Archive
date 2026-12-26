#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"
#include "source2/tier1/keyvalues.h"
#include "source2/interfaces/isoundopsystem.h"

// src: guess - the secondary sound interface hashes names at slot 0, as in host_footsteps.h.
struct ISoundEventHashLookup {
    virtual uint32_t LookupSoundEventHash(const char* pszName) = 0;
};
struct CSoundOpSystem : ISoundOpSystem, ISoundEventHashLookup {};
extern CSoundOpSystem* g_pServerSoundOpSystem; // src: server.dll:0x1254440

// src: RTTI CDAC_Modifier_Shaman_Hex
class CDAC_Modifier_Shaman_Hex : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
    int m_nMoveSpeed; // src: str "movespeed"
    int m_nHops;      // src: str "hops"
};
static_assert(offsetof(CDAC_Modifier_Shaman_Hex, m_nMoveSpeed) == 0x840, "Hex::m_nMoveSpeed");

// src: guess - record the target's hex sound in the current round and start interval thinking.
void CDAC_Modifier_Shaman_Hex::OnCreated(KeyValues* pKV)
{
    m_nMoveSpeed = pKV->GetInt("movespeed");
    m_nHops = pKV->GetInt("hops");
    CDAC_NPC* pParent = GetModifierParent(this);
    CDACGameRules* pRules = g_pDACGameRules;
    if (pRules->m_pRoundCombat) {
        uint32_t hash = g_pServerSoundOpSystem->LookupSoundEventHash("Hero_ShadowShaman.Hex.Target");
        CMsgCombatEvent* pEvent = pRules->m_pRoundCombat->add_events();
        float flTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
        pEvent->set_event_time(flTime - 10000.0f);
        pEvent->set_source_entindex(pParent->m_nEntIndex);
        CMsgCombatEvent_SoundEvent* pSound = pEvent->mutable_details_sound_event();
        pSound->set_soundevent_hash(hash);
        pSound->set_restrict_to_home_team(false);
    }
    m_flThinkInterval = 0.5f;
    m_flThinkTimeAccumulator = 0.0f;
}
