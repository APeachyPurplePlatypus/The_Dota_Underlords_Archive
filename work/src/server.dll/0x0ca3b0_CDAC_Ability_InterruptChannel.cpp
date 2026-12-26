// src: server.dll:0x0ca3b0 (644 B). Ends a running channel before its time: the ability is told through slot 246, the
//      modifiers through MODIFIER_EVENT_ON_ABILITY_END_CHANNEL, the clients through the game event
//      "dota_ability_channel_finished". guess: name of the function and of the event dispatcher. Area game.
#include "source2/server_abilities.h"
#include "source2/entity_handle_set.h"
#include "source2/gameeventmanager.h"
#include "include/fire_modifier_event.h"

// src: guess - missing definitions and missing names have distinct fallbacks.
inline const char* GetAbilityName(const CDAC_Ability* pAbility)
{
    const char* pszName = nullptr;
    if (pAbility->m_pAbilityData) {
        pszName = pAbility->m_pAbilityData->m_pszAbilityName;
        if (!pszName)
            pszName = "";
    }
    return pszName ? pszName : "<NoAbilityName>";
}

void CDAC_Ability::InterruptChannel()
{
    if (!m_bChanneling[0])
        return;
    m_bChanneling[0] = false;
    OnChannelInterrupted(true);

    CModifierParams params;
    SetHandleFromEntity(params.hunit, GetAbilityCaster(this));
    SetHandleFromEntity(params.hAbility, this);
    FireModifierEvent(MODIFIER_EVENT_ON_ABILITY_END_CHANNEL, params);

    IGameEvent* pEvent = g_pGameEventManager->CreateEvent("dota_ability_channel_finished");
    if (pEvent) {
        pEvent->SetBool("interrupted", true);
        pEvent->SetString("abilityname", GetAbilityName(this));
        g_pGameEventManager->FireEvent(pEvent, true);
    }
    m_flChannelStartTime = 0.0f;
}
