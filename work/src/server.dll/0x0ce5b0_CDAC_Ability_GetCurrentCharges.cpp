// src: guess - CDAC_Ability slot 266 (also inherited by CDAC_Ability_Enno_PoisonSpin).
// The charge modifier's stack count tracks the number of charges available.
#include "source2/server_dac_ability_requiem.h"
#include "source2/server_dac_underlord_thinker.h"

int CDAC_Ability::GetCurrentCharges()
{
    CDAC_NPC* pCaster = DACRequiemDetail::GetAbilityCaster(this);
    CDAC_Modifier* pCharges = pCaster->m_pModifierManager->FindModifierByName(GetChargesModifierName(), nullptr);
    if (!pCharges)
        return 0;
    return pCharges->GetStackCount();
}
