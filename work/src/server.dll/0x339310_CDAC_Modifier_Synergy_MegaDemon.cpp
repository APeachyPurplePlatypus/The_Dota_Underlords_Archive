// src: RTTI CDAC_Modifier_Synergy_MegaDemon (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdca188);
//      str "synergy_keyword", "damage_bonus_pct" (OnCreated server.dll:0x339250)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x339300, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_gamemodes.h"

class CDAC_Modifier_Synergy_MegaDemon : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecDamageBonusPct;   // +0x850 str "damage_bonus_pct" (per synergy level)
    CModifierFunctionResult GetModifierProcAttack_BonusDamage_Pure(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_MegaDemon, m_vecDamageBonusPct) == 0x850, "m_vecDamageBonusPct");

// src: schema enum modifierfunction MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PURE (+0x100); registered by FUN_339300
CModifierFunctionResult CDAC_Modifier_Synergy_MegaDemon::GetModifierProcAttack_BonusDamage_Pure(const CModifierParams& params)
{
    if (!g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled())
        return 0.0f;
    int32_t nBonusPct = GetSynergyLevelValue(m_vecDamageBonusPct, GetSynergyLevel());
    return (float)(int32_t)((float)nBonusPct * 0.01f * params.fOriginalDamage);
}
