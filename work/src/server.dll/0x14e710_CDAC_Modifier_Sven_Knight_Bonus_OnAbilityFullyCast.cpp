// src: RTTI CDAC_Modifier_Sven_Knight_Bonus (base CDAC_Modifier);
//      str "sven_gods_strength" (0x14e839);
//      schema enum modifierfunction MODIFIER_EVENT_ON_ABILITY_FULLY_CAST (+0x5a8, 0x14e710, 353 B),
//      registered by DeclareFunctions (0x14e6f0).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-

#include "include/dac_modifier_events.h"
#include "include/dac_modifier_handles.h"
#include "source2/entity_identity_match.h"

class CDAC_Modifier_Sven_Knight_Bonus : public CDAC_Modifier {
public:
    void ApplyKnightBonus(); // src: guess - server.dll:0x14e880
    CModifierFunctionResult OnAbilityFullyCast(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_ABILITY_FULLY_CAST (+0x5a8); server.dll:0x14e710 (353 B)
CModifierFunctionResult CDAC_Modifier_Sven_Knight_Bonus::OnAbilityFullyCast(const CModifierParams& params)
{
    CDAC_NPC* pUnit = ToDACNPC(EntityFromHandle(params.hunit));
    if (pUnit && GetParentUnit(this) && pUnit->InSameTeam(GetParentUnit(this))) {
        CBaseEntity* pAbility = EntityFromHandle(params.hAbility);
        if (pAbility && IdentityNameMatches(pAbility->m_pEntity, "sven_gods_strength")) {
            ApplyKnightBonus();
        }
    }
    return 0.0f;
}
