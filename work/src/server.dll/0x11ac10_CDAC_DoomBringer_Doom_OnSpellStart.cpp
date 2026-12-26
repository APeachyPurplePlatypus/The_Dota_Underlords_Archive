// src: RTTI CDAC_DoomBringer_Doom (base CDAC_Ability; vtable server.dll:0xd02ac0 slot 245);
//      str "modifier_doom_bringer_doom", "duration", "damage"; mac552 server 0x372530 (same body, purge helper
//      0x3573b0 called with flags 2)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"
#include "../../include/source2/server_dac_ability_cast.h"
#include "../../include/source2/server_dac_ability_doom_bringer_doom.h"

// server.dll:0x11ac10 (844 B): strips the target's buffs and dooms it; no effect on an invulnerable target.
void CDAC_DoomBringer_Doom::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;
    if (HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE))
        return;
    float flDuration = GetLevelSpecialValue(m_vecDuration, m_iLevel);
    int nDamage = GetLevelSpecialValue(m_vecDamage, m_iLevel);
    DAC_Purge(pTarget, this, DAC_PURGE_BUFFS);
    KeyValues kv("modifier_doom_bringer_doom");
    kv.SetFloat("duration", flDuration);
    kv.SetInt("damage", nDamage);
    pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_doom_bringer_doom", &kv, false);
}
