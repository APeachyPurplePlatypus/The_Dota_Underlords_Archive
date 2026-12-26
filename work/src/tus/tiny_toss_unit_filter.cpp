// src: RTTI CDAC_Ability_Tiny_Toss, server.dll 0x0e4200
#include "ability_unit_filter_callers.cpp"

CDAC_Modifier* Server_DACFindModifierByName(CDAC_ModifierManager* pMgr, const char* pszName,
                                            CDAC_NPC* pCaster); // src: server.dll:0x298c50

class CDAC_Ability_Tiny_Toss : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - Toss accepts enemies that are not already being tossed.
// The unused type mask is inferred from sibling ability filters.
bool CDAC_Ability_Tiny_Toss::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    if (FUN_0ca640(pTarget, 2, 0x37, 0x1c00000, pCaster->m_iTeamNum) != 0)
        return false;
    if (pTarget->m_bIsPlaceableItem && pTarget->m_nUnitID != 94)
        return false;
    return !Server_DACFindModifierByName(pTarget->m_pModifierManager, "modifier_tiny_toss", nullptr);
}
