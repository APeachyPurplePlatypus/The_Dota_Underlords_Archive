// src: RTTI CDAC_Modifier_Assassin_NyxAssassin, server.dll:0x144580
#include "source2/server_dac_modifier_combat_ops.h"
#include "source2/server_dac_modifier_nyx_assassin.h"

// src: guess - initializes SimpleVanish and triggers Vendetta on the caster.
void CDAC_Modifier_Assassin_NyxAssassin::OnCreated(KeyValues* pKV)
{
    using DACJullHappyHourDetail::LookupModifierDACNPC;
    CDAC_Modifier_Assassin_SimpleVanish::OnCreated(pKV);

    auto* pVendetta = static_cast<CDAC_Modifier_Nyx_Assassin_Vendetta*>(
        Server_DACFindModifierByName(LookupModifierDACNPC(m_hCaster)->m_pModifierManager,
                                     "modifier_nyx_assassin_vendetta", nullptr));
    if (pVendetta)
        pVendetta->m_bTriggered = true;

    Server_DACPlayUnitSound(g_pDACGameRulesCombat, LookupModifierDACNPC(m_hCaster), true,
                            "Hero_BountyHunter.WindWalk", nullptr, false);
}
