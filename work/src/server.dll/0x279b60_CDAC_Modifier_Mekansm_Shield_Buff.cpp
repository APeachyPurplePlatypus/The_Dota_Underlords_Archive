// src: RTTI CDAC_Modifier_Mekansm_Shield_Buff (base CDAC_Modifier; vtable server.dll:0xd8e238);
//      str "support_shield" (OnCreated server.dll:0x2798f0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x279b50, vtable slot 75).
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "source2/server_dac_modifier_barriers.h"

// server.dll:0x2a2d00: removes a modifier (same declaration as DACLCDuelAllyDetail::ModifierDestroy in
// work/include/source2/server_dac_modifier_lc_duel_ally.h).
void FUN_2a2d00(CDAC_Modifier* pModifier, bool bImmediate);

// src: schema enum modifierfunction MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK (+0x430); registered by FUN_279b50
CModifierFunctionResult CDAC_Modifier_Mekansm_Shield_Buff::GetModifierTotal_ConstantBlock(const CModifierParams& params)
{
    if (params.nDamageflags & DAC_DAMAGE_FLAG_HPLOSS)
        return 0.0f;
    if (params.fDamage <= 0.0f)
        return 0.0f;
    m_flDamageAbsorbed += params.fDamage;
    float flShield = (float)m_nSupportShield;
    bool bShieldBroken = m_flDamageAbsorbed > flShield;
    float flBlock = bShieldBroken ? params.fDamage - (m_flDamageAbsorbed - flShield) : params.fDamage;
    if (bShieldBroken)
        FUN_2a2d00(this, false);
    return flBlock;
}
