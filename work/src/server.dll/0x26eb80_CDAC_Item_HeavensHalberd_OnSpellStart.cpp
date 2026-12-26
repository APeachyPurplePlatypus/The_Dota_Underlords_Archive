// src: RTTI CDAC_Item_HeavensHalberd (base CDAC_Item; vtable server.dll:0xd978a0 slot 245);
//      str "modifier_heavens_halberd_debuff", "duration"; item key "disarm_duration"
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"
#include "../../include/source2/server_dac_ability_cast.h"
#include "../../include/source2/server_dac_item_heavens_halberd.h"

// server.dll:0x26eb80 (458 B, 5 chunks): disarms the cast target for the per-level "disarm_duration".
void CDAC_Item_HeavensHalberd::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;
    KeyValues kv("modifier_heavens_halberd_debuff");
    kv.AddFloat("duration", GetLevelSpecialValue(m_vecDisarmDuration, m_iLevel));
    pTarget->AddNewModifier(GetAbilityParentEntity(this), this, "modifier_heavens_halberd_debuff", &kv, false);
}
