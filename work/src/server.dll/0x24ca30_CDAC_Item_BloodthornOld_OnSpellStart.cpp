// src: RTTI CDAC_Item_BloodthornOld (base CDAC_Item; work/include/source2/dac_item_lists.h);
//      str "CDAC_Item_BloodthornOld::OnSpellStart", "duration", "target_crit_multiplier",
//          "modifier_bloodthorn_old_debuff", "DOTA_Item.Bloodthorn.Activate"
#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_sound.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/dac_item_lists.h"
#include "source2/server_dac_ability_cast.h"
#include "include/dac_ability_owner_handles.h"

// server.dll:0x24ca30 (793 B, 5 chunks)
void CDAC_Item_BloodthornOld::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (!pTarget)
        return;

    KeyValues kv("CDAC_Item_BloodthornOld::OnSpellStart");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecSilenceDuration, m_iLevel));
    kv.SetInt("target_crit_multiplier", GetLevelSpecialValue(m_vecTargetCritMultiplier, m_iLevel));

    pTarget->AddNewModifier(GetOwnerUnit(this), this, "modifier_bloodthorn_old_debuff", &kv, false);
    RecordSoundEvent(pTarget, "DOTA_Item.Bloodthorn.Activate");
}
