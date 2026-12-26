// src: RTTI CDAC_Modifier_SpiritBrother_TriangleAttack (vtable slot 80 = GetStatusEffectName),
//      RTTI CDAC_Modifier_SpiritBrother_JumpForTriangleAttack : CDAC_Modifier_Assassin_SimpleVanish (slots 93 / 95);
//      strings "npc_dota_hero_storm_spirit" ... "particles/gameplay/synergy/spirit/spirit_*.vpcf";
//      host.dll units loader key "dota_unit_name" (DACUnitDef +0x28).
// Spirit alliance particle names: each of the five spirit heroes has its own variant of every effect, chosen by the
// Dota unit name of the modifier's parent; other units get the plain effect. Five functions with the same chain.
// Recipe: --toolset 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "include/gm1_dac_spirit_brother.h"

// server.dll:0x343350 (911 B); caller FUN_343780 (Synergy_SpiritBrother code)
const char* SpiritBrother_GetGodrayParticleName(const CDAC_Modifier* pModifier)
{
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_storm_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_storm_godray.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_ember_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_ember_godray.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_earth_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_earth_godray.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_void_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_void_godray.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_legion_commander")) {
        return "particles/gameplay/synergy/spirit/spirit_legion_godray.vpcf";
    }
    return "particles/gameplay/synergy/spirit/spirit_godray.vpcf";
}

// server.dll:0x3446b0 (911 B); vtable slots 93 and 95 hold the same address (identical bodies folded by the linker)
const char* CDAC_Modifier_SpiritBrother_JumpForTriangleAttack::GetVanishParticleName()
{
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_storm_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_storm_teleport.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_ember_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_ember_teleport.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_earth_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_earth_teleport.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_void_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_void_teleport.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_legion_commander")) {
        return "particles/gameplay/synergy/spirit/spirit_legion_teleport.vpcf";
    }
    return "particles/gameplay/synergy/spirit/spirit_teleport.vpcf";
}

const char* CDAC_Modifier_SpiritBrother_JumpForTriangleAttack::GetAppearParticleName()
{
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_storm_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_storm_teleport.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_ember_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_ember_teleport.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_earth_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_earth_teleport.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_void_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_void_teleport.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_legion_commander")) {
        return "particles/gameplay/synergy/spirit/spirit_legion_teleport.vpcf";
    }
    return "particles/gameplay/synergy/spirit/spirit_teleport.vpcf";
}

// server.dll:0x346af0 (911 B)
const char* CDAC_Modifier_SpiritBrother_TriangleAttack::GetStatusEffectName()
{
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_storm_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_storm_charge.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_ember_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_ember_charge.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_earth_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_earth_charge.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_void_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_void_charge.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(this))->m_strDotaUnitName.Get(), "npc_dota_hero_legion_commander")) {
        return "particles/gameplay/synergy/spirit/spirit_legion_charge.vpcf";
    }
    return "particles/gameplay/synergy/spirit/spirit_charge_base.vpcf";
}

// server.dll:0x346e80 (911 B); callers FUN_34646a (two sites)
const char* SpiritBrother_GetRopeParticleName(const CDAC_Modifier* pModifier)
{
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_storm_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_storm_rope.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_ember_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_ember_rope.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_earth_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_earth_rope.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_void_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_void_rope.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_legion_commander")) {
        return "particles/gameplay/synergy/spirit/spirit_legion_rope.vpcf";
    }
    return "particles/gameplay/synergy/spirit/spirit_rope.vpcf";
}

// server.dll:0x347210 (911 B); caller FUN_345891
const char* SpiritBrother_GetImpactParticleName(const CDAC_Modifier* pModifier)
{
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_storm_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_storm_impact.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_ember_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_ember_impact.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_earth_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_earth_impact.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_void_spirit")) {
        return "particles/gameplay/synergy/spirit/spirit_void_impact.vpcf";
    }
    if (StringsEqual(GetUnitDef(GetModifierParent(pModifier))->m_strDotaUnitName.Get(), "npc_dota_hero_legion_commander")) {
        return "particles/gameplay/synergy/spirit/spirit_legion_impact.vpcf";
    }
    return "particles/gameplay/synergy/spirit/spirit_impact.vpcf";
}
