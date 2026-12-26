// src: RTTI, schema CDAC_ArcWarden_MagneticField derives from CDAC_Ability.
// src: str "modifier_arc_warden_magnetic_field_inside" at server.dll:0xd27d58.
#include "source2/server_dac_ability_requiem.h"

// Partial declaration for the target check. No ability-specific fields are read.
class CDAC_ArcWarden_MagneticField : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - server.dll:0x132c10 accepts living allies outside an existing magnetic field.
bool CDAC_ArcWarden_MagneticField::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget || !pTarget->IsAlive())
        return false;
    if (pTarget->m_iTeamNum != DACRequiemDetail::GetAbilityCaster(this)->m_iTeamNum)
        return false;
    if (pTarget->m_pModifierManager->FindModifierByName("modifier_arc_warden_magnetic_field_inside", nullptr))
        return false;
    return true;
}
