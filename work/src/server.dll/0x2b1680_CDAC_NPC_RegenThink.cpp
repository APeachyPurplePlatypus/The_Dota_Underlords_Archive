// src: RTTI .?AVCDAC_NPC@@ (vtable slot 215, server.dll:0x2b1680);
//      schema CDAC_NPC::m_bCombatStarted (+0x869), m_flHealthThinkRegen (+0x4bc), m_flHealthRegenCounter (+0x4b8),
//      m_flManaThinkRegen (+0x4c4), m_flManaRegenCounter (+0x4c0);
//      schema enum modifierfunction MODIFIER_EVENT_ON_HEALTH_REGENED (231);
//      callees server.dll:0x2b6880 (Heal), 0x2a5700 (DispatchModifierEvent), 0x2b4780 (ReduceMana), 0x2b4580 (GiveMana).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-.

#include <math.h>
#include "include/dac_modifier_events.h"
#include "source2/entity_handle_parts.h"

int HealUnit(CDAC_NPC* pUnit, float flAmount, CBaseEntity* pInflictor, bool bArg4, bool bArg5, CDAC_NPC* pHealer); // src: server.dll:0x2b6880 guess: name
void DispatchModifierEvent(modifierfunction eEvent, const CModifierParams& params);                                 // src: server.dll:0x2a5700 guess: name
void ReduceMana(CDAC_NPC* pUnit, float flMana);                                                                     // src: server.dll:0x2b4780 guess: name
void GiveMana(CDAC_NPC* pUnit, float flMana);                                                                       // src: server.dll:0x2b4580 guess: name

// server.dll:0x2b1680 (651 B, 5 chunks)
// guess: name RegenThink (server_entities.h slot 215)
void CDAC_NPC::RegenThink()
{
    if (!m_bCombatStarted)
        return;

    float flHealthRegen = GetHealthRegen();
    m_flHealthThinkRegen = flHealthRegen;
    m_flHealthRegenCounter += flHealthRegen * 0.1f;
    int nHealthRegen = (int)floorf(m_flHealthRegenCounter);
    if (nHealthRegen != 0) {
        int nHealed = HealUnit(this, (float)nHealthRegen, nullptr, false, true, this);
        CModifierParams params;
        SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(params.hunit), this);
        params.fGain = (float)nHealed;
        DispatchModifierEvent(MODIFIER_EVENT_ON_HEALTH_REGENED, params);
        m_flHealthRegenCounter -= (float)nHealthRegen;
    }

    float flManaRegen = GetManaRegen();
    m_flManaThinkRegen = flManaRegen;
    m_flManaRegenCounter += flManaRegen * 0.1f;
    int nManaRegen = (int)floorf(m_flManaRegenCounter);
    if (nManaRegen != 0) {
        if (nManaRegen < 0) {
            ReduceMana(this, (float)(-nManaRegen));
        } else {
            GiveMana(this, (float)nManaRegen);
        }
        m_flManaRegenCounter -= (float)nManaRegen;
    }
}
