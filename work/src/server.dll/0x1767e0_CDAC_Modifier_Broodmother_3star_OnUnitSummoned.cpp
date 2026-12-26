// src: RTTI CDAC_Modifier_Broodmother_3star (base CDAC_Modifier; vtable server.dll:0xcbe1f8);
//      str "modifier_broodmother_3star_buff"
// Modifier-function handler of the class (registered by DeclareFunctions, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_gamemodes.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_Broodmother_3star : public CDAC_Modifier {
public:
    CModifierFunctionResult OnUnitSummoned(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_UNIT_SUMMONED (+0x7a0)
// server.dll:0x1767e0 (1034 B)
// The summoned unit ids 101 / 102 are the two spiderling unit definitions (m_nUnitID range test `id - 101 <= 1`).
CModifierFunctionResult CDAC_Modifier_Broodmother_3star::OnUnitSummoned(const CModifierParams& params)
{
    if (GetModifierParent(this)->IsAlive()) {
        int nUnitID = ToDACNPC(EntityFromHandle(params.htarget))->m_nUnitID;
        if (GetModifierParent(this)->InSameTeam(ToDACNPC(EntityFromHandle(params.htarget)))
            && g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled()
            && GetModifierParent(this)->m_nRank == 3 && (nUnitID == 101 || nUnitID == 102)) {
            KeyValues kv("modifier_broodmother_3star_buff");
            ToDACNPC(EntityFromHandle(params.htarget))->AddNewModifier(GetModifierCaster(this), GetModifierAbility(this), "modifier_broodmother_3star_buff", &kv, false);
        }
    }
    return 0.0f;
}
