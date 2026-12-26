// src: RTTI CDAC_Ability_ShadowShamanVoodoo (base CDAC_Ability; vtable server.dll:0xcfbc20 slot 245);
//      str "modifier_shadow_shaman_voodoo", "duration", "movespeed"
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"
#include "../../include/source2/server_dac_ability_cast.h"
#include "../../include/source2/server_dac_ability_shadow_shaman_voodoo.h"

// server.dll:0x12a560 (588 B, 5 chunks): hexes the cast target unless it is magic immune, invulnerable or reflects
// the spell; the modifier is added without status resistance.
void CDAC_Ability_ShadowShamanVoodoo::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;
    if (HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE))
        return;
    if (HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE))
        return;
    if (DAC_TriggerSpellReflect(pTarget, this))
        return;
    m_pLastTarget = pTarget;
    KeyValues kv("modifier_shadow_shaman_voodoo");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetInt("movespeed", GetLevelSpecialValue(m_vecMoveSpeed, m_iLevel));
    pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_shadow_shaman_voodoo", &kv, true);
}
