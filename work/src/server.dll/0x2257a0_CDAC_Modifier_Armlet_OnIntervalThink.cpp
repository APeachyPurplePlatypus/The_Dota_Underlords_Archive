// CDAC_Modifier_Armlet::OnIntervalThink: the health the armlet takes from the unit that carries it.
// src: RTTI CDAC_Modifier_Armlet; modifierstate enum; members as in its OnRefresh (server.dll:0x225730, str "attack_damage", "health_loss_per_second")
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_caster_handle.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_health_component.h"

class CDAC_Modifier_Armlet : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // server.dll:0x2257a0

    int32_t m_nAttackDamage;        // +0x840
    int32_t m_nUnknown844;          // +0x844
    int32_t m_nHealthLossPerSecond; // +0x848
    float m_flTickInterval;         // +0x84c guess: name
};
static_assert(offsetof(CDAC_Modifier_Armlet, m_flTickInterval) == 0x84c, "m_flTickInterval");

// guess: name. A living unit never drops below one health by the drain.
static inline void SetHealthAboveZero(CDAC_NPC* pUnit, int32_t nHealth)
{
    if (pUnit->m_lifeState == LIFE_ALIVE)
        pUnit->SetHealth(nHealth < 1 ? 1 : nHealth);
}

// server.dll:0x2257a0 (674 B)
void CDAC_Modifier_Armlet::OnIntervalThink()
{
    if (!GetParentUnit(this)->IsAlive())
        return;
    if (HasModifierState(GetParentUnit(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return;
    if (!GetParentUnit(this)->m_bCombatStarted)
        return;

    CDAC_Ability* pAbility = GetSourceAbility(this); // not used further, but the cast is in the shipped code
    (void)pAbility;
    SetHealthAboveZero(GetCasterUnit(this), GetCasterUnit(this)->m_iHealth - m_nHealthLossPerSecond * m_flTickInterval);
}
