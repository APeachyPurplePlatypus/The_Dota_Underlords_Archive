// src: RTTI - CBaseEntity -> CDAC_Ability -> CDAC_Ability_Spectre_3star.
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_handles.h"
#include "source2/server_dac_ability_cast.h"

class CDAC_Ability_Spectre_3star : public CDAC_Ability {
public:
    // src: guess - first derived slot (+0x878), receives parent and current enemy.
    virtual void Trigger(CDAC_NPC* parent, CDAC_NPC* enemy);
};

// src: RTTI - CDAC_Modifier_Spectre_3star_Trigger
class CDAC_Modifier_Spectre_3star_Trigger : public CDAC_Modifier {
public:
    void OnIntervalThink() override;
    float m_flDelay; // src: str - "delay" in OnCreated
};

// server.dll:0x30d140 (563 B)
void CDAC_Modifier_Spectre_3star_Trigger::OnIntervalThink()
{
    if (EntityFromHandle(GetModifierParent(this)->m_hAbility))
        return;

    auto* ability = dynamic_cast<CDAC_Ability_Spectre_3star*>(GetModifierAbility(this));
    if (ability)
        ability->Trigger(GetParentUnit(this), GetParentUnit(this)->GetCurrentEnemy());

    FUN_2a2d00(this, false);
}
