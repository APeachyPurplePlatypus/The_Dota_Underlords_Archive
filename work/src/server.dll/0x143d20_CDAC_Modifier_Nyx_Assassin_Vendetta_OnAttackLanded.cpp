// src: RTTI CDAC_Modifier_Nyx_Assassin_Vendetta (base CDAC_Modifier; vtable server.dll:0xcc4ed8);
//      str "bonus_damage", "break_duration", "hits_to_trigger" (OnCreated server.dll:0x143c90)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x143c60, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_gamemodes.h"

class CDAC_Modifier_Nyx_Assassin_Vendetta : public CDAC_Modifier {
public:
    int32_t m_nBonusDamage;     // +0x840 str "bonus_damage"
    float m_flBreakDuration;    // +0x844 str "break_duration"
    int32_t m_nHitsToTrigger;   // +0x848 str "hits_to_trigger"
    bool m_bTriggered;          // +0x84c guess: name; set once the hit count reaches hits_to_trigger at rank 3
    int32_t m_nHits;            // +0x850 guess: name; landed attacks of the parent counted by this handler
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Nyx_Assassin_Vendetta, m_nHits) == 0x850, "m_nHits");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED (+0x568); registered by FUN_143c60
CModifierFunctionResult CDAC_Modifier_Nyx_Assassin_Vendetta::OnAttackLanded(const CModifierParams& params)
{
    CDAC_NPC* pAttacker = ToDACNPC(LookupEntity(params.hattacker));
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pAttacker || !pTarget)
        return 0.0f;
    if (pAttacker != GetModifierParent(this))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    ++m_nHits;
    if (m_nHits >= m_nHitsToTrigger && g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled()
        && GetModifierParent(this)->m_nRank == 3)
        m_bTriggered = true;
    return 0.0f;
}
