// src: RTTI (.?AVCDAC_Pudge_MeatHook@@, .?AVCDAC_Ability_Omniknight_Purification@@,
//      .?AVCDAC_Ability_CrystalMaiden_Frostbite@@, .?AVCDAC_DoomBringer_Doom@@,
//      .?AVCDAC_Ability_Slardar_Amplify_Damage@@, .?AVCDAC_Ability_Legion_Commander_Duel@@,
//      .?AVCDAC_ShadowShaman_MassSerpentWard@@ in server.dll, vtable slot 219 CanCastOnTarget);
//      str ("modifier_crystal_maiden_frostbite", "modifier_doom_bringer_doom", "modifier_slardar_amplify_damage");
//      schema CDAC_NPC, DACUnitDef, CDACGameRules (work/schemas/server.dll.json).
// Authentic /GL LTCG UnitFilter caller group (extends already-matched ability_unit_filter_callers.cpp).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include "ability_unit_filter_callers.cpp"
#include "source2/server_dac_gamerules_w20.h"

CDAC_Modifier* Server_DACFindModifierByName(CDAC_ModifierManager* pMgr, const char* pszName,
                                            CDAC_NPC* pCaster); // src: server.dll:0x298c50

// src: RTTI CDAC_Pudge_MeatHook, slot 219, server.dll:0x10a5a0 (169 B)
class CDAC_Pudge_MeatHook : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - enemy target filter for Meat Hook (excludes high/motion-controlled units via 0xc00000)
bool CDAC_Pudge_MeatHook::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 2, 0x37, 0xc00000, pCaster->m_iTeamNum) == 0;
}

// src: RTTI CDAC_Ability_Omniknight_Purification, slot 219, server.dll:0x1189d0 (169 B)
class CDAC_Ability_Omniknight_Purification : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - friendly target filter for Purification (excludes non-special summons via 0x1000)
bool CDAC_Ability_Omniknight_Purification::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 1, 0x37, 0x1000, pCaster->m_iTeamNum) == 0;
}

// src: RTTI CDAC_Ability_CrystalMaiden_Frostbite, slot 219, server.dll:0x15d200 (204 B)
class CDAC_Ability_CrystalMaiden_Frostbite : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - enemy target not already afflicted by Frostbite
bool CDAC_Ability_CrystalMaiden_Frostbite::CanCastOnTarget(CDAC_NPC* pTarget)
{
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    if (FUN_0ca640(pTarget, 2, 0x37, 0, pCaster->m_iTeamNum) != 0)
        return false;
    if (Server_DACFindModifierByName(pTarget->m_pModifierManager, "modifier_crystal_maiden_frostbite", nullptr))
        return false;
    return true;
}

// src: RTTI CDAC_DoomBringer_Doom, slot 219, server.dll:0x11b0f0 (217 B)
class CDAC_DoomBringer_Doom : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - non-null non-underlord enemy not already Doomed
bool CDAC_DoomBringer_Doom::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget)
        return false;
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    if (FUN_0ca640(pTarget, 2, 0x37, 0x2000000, pCaster->m_iTeamNum) != 0)
        return false;
    if (Server_DACFindModifierByName(pTarget->m_pModifierManager, "modifier_doom_bringer_doom", nullptr))
        return false;
    return true;
}

// src: RTTI CDAC_Ability_Slardar_Amplify_Damage, slot 219, server.dll:0x0ebdd0 (233 B)
class CDAC_Ability_Slardar_Amplify_Damage : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - enemy target not already afflicted by Corrosive Haze
bool CDAC_Ability_Slardar_Amplify_Damage::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget)
        return false;
    if (Server_DACFindModifierByName(pTarget->m_pModifierManager, "modifier_slardar_amplify_damage", nullptr))
        return false;
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 2, 0x37, 0, pCaster->m_iTeamNum) == 0;
}

// src: RTTI CDAC_Ability_Legion_Commander_Duel, slot 219, server.dll:0x13edd0 (260 B)
class CDAC_Ability_Legion_Commander_Duel : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - enemy target capable of attacking and not in modifier state 33
bool CDAC_Ability_Legion_Commander_Duel::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget)
        return false;
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    if (FUN_0ca640(pTarget, 2, 0x37, 0, pCaster->m_iTeamNum) != 0)
        return false;
    if (HasModifierState(pTarget, static_cast<modifierstate>(33)))
        return false;
    const DACUnitDef* pDef = g_pDACGameRulesGM ? g_pDACGameManager->FindUnitDefinition(pTarget->m_nUnitID) : nullptr;
    if (pDef->m_bDisableAttack)
        return false;
    return true;
}

// src: RTTI CDAC_ShadowShaman_MassSerpentWard, slot 219, server.dll:0x16e560 (342 B)
class CDAC_ShadowShaman_MassSerpentWard : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
};

// src: guess - enemy target (3-star Mass Serpent Ward skips hexed enemies)
bool CDAC_ShadowShaman_MassSerpentWard::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled() &&
        GetAbilityCaster(this)->m_nRank == 3 &&
        HasModifierState(pTarget, MODIFIER_STATE_HEXED))
        return false;
    CDAC_NPC* pCaster = GetAbilityCaster(this);
    return FUN_0ca640(pTarget, 2, 0x37, 0, pCaster->m_iTeamNum) == 0;
}
