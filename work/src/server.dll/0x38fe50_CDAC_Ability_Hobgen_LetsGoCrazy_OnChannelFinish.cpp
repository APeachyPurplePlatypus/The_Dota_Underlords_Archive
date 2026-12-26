// CDAC_Ability_Hobgen_LetsGoCrazy::OnChannelFinish: the modifier of the cast ends with the channel.
// src: RTTI CDAC_Ability_Hobgen_LetsGoCrazy, vtable slot 244; str "modifier_hobgen_letsgocrazy_cast"
#include "include/dac_modifier_events.h"
#include "include/dac_ability_owner_handles.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

class CDAC_Ability_Hobgen_LetsGoCrazy : public CDAC_Ability {
public:
    void OnChannelFinish(float flChannelTime) override; // server.dll:0x38fe50
};

// server.dll:0x38fe50 (267 B)
void CDAC_Ability_Hobgen_LetsGoCrazy::OnChannelFinish(float flChannelTime)
{
    CDAC_Modifier* pModifier = GetOwnerUnit(this)->m_pModifierManager->FindModifierByName("modifier_hobgen_letsgocrazy_cast", GetOwnerUnit(this));
    if (pModifier)
        FUN_2a2d00(pModifier, false);
}
