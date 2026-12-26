// src: RTTI CDAC_Ability_Weaver_Shukuchi (vtable server.dll:0xcef878 slot 236); str "modifier_elf_buff";
//      mac552 server 0x4343d0 (same body: GetCaster() state test, then FindModifierByName(name, null) == null)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"
#include "../../include/source2/server_dac_ability_cast.h"
#include "../../include/source2/server_dac_ability_weaver_shukuchi.h"

// server.dll:0x144ce0 (243 B): not castable while the caster is rooted or carries modifier_elf_buff.
bool CDAC_Ability_Weaver_Shukuchi::CheckCastCondition()
{
    if (HasModifierState(GetAbilityCaster(this), MODIFIER_STATE_ROOTED))
        return false;
    if (GetAbilityCaster(this)->m_pModifierManager->FindModifierByName("modifier_elf_buff", nullptr))
        return false;
    return true;
}
