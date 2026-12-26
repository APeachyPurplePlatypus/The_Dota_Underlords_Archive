// src: RTTI, schema - CDAC_Ability_Jull_Punchtron derives from CDAC_Ability_Underlord.
#include "source2/server_abilities.h"
#include "source2/server_dac_ability_requiem.h"

// Partial declaration. Target selection uses only inherited state.
class CDAC_Ability_Jull_Punchtron : public CDAC_Ability_Underlord {
public:
    void* FindBestTarget() override;
};

// src: guess - select the caster's current enemy if it passes the ability's target check.
void* CDAC_Ability_Jull_Punchtron::FindBestTarget()
{
    using DACRequiemDetail::GetAbilityCaster;
    if (GetAbilityCaster(this)->GetCurrentEnemy() &&
        CanCastOnTarget(GetAbilityCaster(this)->GetCurrentEnemy()))
        return GetAbilityCaster(this)->GetCurrentEnemy();

    return nullptr;
}
