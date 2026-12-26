// src: RTTI CDAC_Modifier_Crystal_Maiden_3star_Buff (base CDAC_Modifier; vtable server.dll:0xcbc788);
//      str "cooldown_reduction" (OnCreated server.dll:0x1723e0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x172540, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_gamemodes.h"

class CDAC_Modifier_Crystal_Maiden_3star_Buff : public CDAC_Modifier {
public:
    int32_t m_nCooldownReduction;   // +0x840 str "cooldown_reduction"
    CModifierFunctionResult GetModifierPercentageCooldownStacking(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Crystal_Maiden_3star_Buff, m_nCooldownReduction) == 0x840, "m_nCooldownReduction");

// src: schema enum modifierfunction MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE_STACKING (+0x3d0); registered by FUN_172540
CModifierFunctionResult CDAC_Modifier_Crystal_Maiden_3star_Buff::GetModifierPercentageCooldownStacking(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)
        || !g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled()
        || GetModifierCaster(this)->m_nRank != 3)
        return 0.0f;
    return (float)m_nCooldownReduction;
}
