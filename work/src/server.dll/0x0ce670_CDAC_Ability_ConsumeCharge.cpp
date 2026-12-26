// src: guess - CDAC_Ability slot 267 asks the caster's charge modifier to consume a charge.
#include "source2/server_dac_ability_requiem.h"
#include "source2/server_dac_underlord_thinker.h"

void CDAC_Ability::ConsumeCharge()
{
    CDAC_NPC* pCaster = DACRequiemDetail::GetAbilityCaster(this);
    CDAC_Modifier* pCharges = pCaster->m_pModifierManager->FindModifierByName(GetChargesModifierName(), nullptr);
    if (pCharges)
        pCharges->ConsumeCharge();
}
