#define GAME_DLL
#include "source2/server_dac_particlemgr.h"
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

// src: RTTI CDAC_Modifier_Enchantress_Untouchable_Slow
class CDAC_Modifier_Enchantress_Untouchable_Slow : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
    int m_nSlowAttackSpeed; // src: str "slow_attack_speed"
};

// src: guess - play the one-shot effect on the parent and record its sound for combat playback.
void CDAC_Modifier_Enchantress_Untouchable_Slow::OnCreated(KeyValues* pKV)
{
    int nParticle = g_pDACParticleManager->CreateParticle(
        "particles/units/heroes/hero_enchantress/enchantress_untouchable.vpcf", 7, GetModifierParent(this));
    g_pDACParticleManager->ReleaseParticleIndex(nParticle);

    CDAC_NPC* pParent = GetModifierParent(this);
    CDACGameRules* pRules = g_pDACGameRules;
    if (pRules->m_pRoundCombat) {
        uint32_t hash = g_pServerSoundOpSystem->LookupSoundEventHash("Hero_Enchantress.Untouchable");
        CMsgCombatEvent* pEvent = pRules->m_pRoundCombat->add_events();
        float flTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
        pEvent->set_event_time(flTime - 10000.0f);
        pEvent->set_source_entindex(pParent->m_nEntIndex);
        CMsgCombatEvent_SoundEvent* pSound = pEvent->mutable_details_sound_event();
        pSound->set_soundevent_hash(hash);
        pSound->set_restrict_to_home_team(false);
    }
    m_nSlowAttackSpeed = pKV->GetInt("slow_attack_speed");
}
