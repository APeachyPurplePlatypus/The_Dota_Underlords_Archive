// src: RTTI and strings; server.dll:0x35d9d0

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_dac_talent.h"

class CDAC_Modifier_AnessixMartyrsBoon : public CDAC_Modifier {
public:
    CModifierFunctionResult OnDeath(const CModifierParams& params); // src: server.dll:0x35d9d0
};

// The talent breaks the killer of the unit, except an underlord.
CModifierFunctionResult CDAC_Modifier_AnessixMartyrsBoon::OnDeath(const CModifierParams& params) {
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (!pUnit || pUnit != GetModifierParent(this))
        return 0.0f;
    CDAC_NPC* pKiller = ToDACNPC(EntityFromHandle(params.hattacker));
    if (!pKiller)
        return 0.0f;
    const DACUnitDef* pKillerDef = g_pDACGameRules ? g_pDACGameManager->FindUnitDefinition(pKiller->m_nUnitID) : nullptr;
    if (pKillerDef && pKillerDef->m_bIsUnderlord)
        return 0.0f;

    KeyValues kv("modifier_break");
    CDAC_Talent* pTalent = FUN_2bfec0(GetModifierCaster(this), "instant_regret_talent");
    if (pTalent)
        kv.MergeFrom(pTalent->m_pTalentKV, KeyValues::MERGE_KV_UPDATE);
    ToDACNPC(EntityFromHandle(params.hattacker))->AddNewModifier(GetModifierParent(this), GetModifierAbility(this), "modifier_break", &kv, false);
    return 0.0f;
}
