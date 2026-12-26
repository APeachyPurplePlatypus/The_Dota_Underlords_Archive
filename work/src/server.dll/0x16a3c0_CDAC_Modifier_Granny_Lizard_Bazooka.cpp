#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"

// src: RTTI CDAC_Modifier_Granny_Lizard_Bazooka
class CDAC_Modifier_Granny_Lizard_Bazooka : public CDAC_Modifier {
public:
    void OnDestroy() override;
};

// src: guess - CDAC_Modifier slot 71, server.dll:0x16a3c0 stops both caster gestures.
void CDAC_Modifier_Granny_Lizard_Bazooka::OnDestroy()
{
    CDAC_NPC* pCaster = GetModifierCaster(this);
    if (!pCaster)
        return;

    {
        CDAC_NPC* pUnit = pCaster;
        CMsgCombatEvent* pEvent = g_pDACGameRules->m_pRoundCombat->add_events();
        float flTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
        pEvent->set_event_time(flTime - 10000.0f);
        pEvent->set_source_entindex(pUnit->m_nEntIndex);
        pEvent->mutable_details_stop_gesture()->set_activity(0x5ef);
    }
    {
        CDAC_NPC* pUnit = GetModifierCaster(this);
        CMsgCombatEvent* pEvent = g_pDACGameRules->m_pRoundCombat->add_events();
        float flTime = gpGlobals ? gpGlobals->GetCurTime() : 0.0f;
        pEvent->set_event_time(flTime - 10000.0f);
        pEvent->set_source_entindex(pUnit->m_nEntIndex);
        pEvent->mutable_details_stop_gesture()->set_activity(0x6be);
    }
}
