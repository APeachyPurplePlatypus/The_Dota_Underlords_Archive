// Unity build lets LTCG remove the unused type filter in the call to UnitFilter.
#include "../server.dll/0x0ca640_UnitFilter.cpp"

// src: RTTI CDAC_Ability_Spectre_SpectralDagger, slot 219, server.dll:0x0d7a40
class CDAC_Ability_Spectre_SpectralDagger : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - test an enemy target against the caster's team.
// The unused type mask is inferred from other callers (cross-platform-views-g6.md, 4.2).
bool CDAC_Ability_Spectre_SpectralDagger::CanCastOnTarget(CDAC_NPC* pTarget)
{
    return FUN_0ca640(pTarget, 2, 0x37, 0x400010, GetAbilityCaster(this)->m_iTeamNum) == 0;
}

// src: RTTI CDAC_Ability_Lich_FrostShield, slot 219, server.dll 0x127520.
// src: guess - CanCastOnTarget accepts units passing the friendly team filter.
// The type mask is inferred from sibling calls. The linked Windows caller
// omits it because the unit filter never reads its third parameter.
#include "source2/server_dac_ability_lich_frost_shield.h"


bool CDAC_Ability_Lich_FrostShield::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 1, 0x37, 0, pCaster->m_iTeamNum) == 0;
}

// src: RTTI CDAC_Ability_Warlock_Shadow_Word, server.dll:0x12fad0 (165 B)
// src: schema CBaseEntity::m_hOwnerEntity (+0x31c), m_iTeamNum (+0x23f)

class CDAC_Ability_Warlock_Shadow_Word : public CDAC_Ability {
public:
    bool IsValidTarget(CDAC_NPC* pTarget);
};

// src: guess - accept a target from either team if the unit filter succeeds.
// Type mask inferred from sibling calls (cross-platform-views-g6.md section 4.2).
bool CDAC_Ability_Warlock_Shadow_Word::IsValidTarget(CDAC_NPC* pTarget)
{
    return FUN_0ca640(pTarget, 3, 0x37, 0, GetAbilityCaster(this)->m_iTeamNum) == 0;
}

// src: RTTI CDAC_Viper_NetherToxin, server.dll:0x0dafd0
class CDAC_Viper_NetherToxin : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - enemy target with the height restriction. The unused type
// mask is inferred from sibling ability filters and eliminated by LTCG.
bool CDAC_Viper_NetherToxin::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 2, 0x37, 1 << 22, pCaster->m_iTeamNum) == 0;
}
