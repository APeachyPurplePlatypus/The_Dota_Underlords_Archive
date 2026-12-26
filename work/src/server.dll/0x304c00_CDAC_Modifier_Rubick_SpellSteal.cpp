#include "source2/server_entities.h"
#include "source2/server_timers.h"
#include "source2/dac_modifier.h"
#include "source2/tier1/utlhashmaplarge.h"

static float TimerTime()
{
    CGlobalVarsBase* globals = gpGlobals;
    if (!globals)
        return 0.0f;
    return globals->GetCurTime();
}

// src: RTTI CDAC_Modifier_Rubick_SpellSteal, slot 67 immediately before OnCreated.
class CDAC_Modifier_Rubick_SpellSteal : public CDAC_Modifier {
public:
    void OnIntervalThink() override;
    // src: guess - slots 93 and 94 remove a queued spell and test its caster.
    virtual void RemoveQueuedSpell(CHandle<CDAC_NPC> hCaster);
    virtual bool IsCasterActive(CHandle<CDAC_NPC> hCaster);

    float m_flQueueDuration; // OnCreated reads "queue_duration"
    int m_nRadius;           // OnCreated reads "radius"
    CUtlHashMapLarge<CHandle<CDAC_NPC>, CountdownTimer> m_QueuedSpells;
};

void CDAC_Modifier_Rubick_SpellSteal::OnIntervalThink()
{
    for (int i = 0; i < m_QueuedSpells.MaxElement(); ++i) {
        if (!m_QueuedSpells.IsValidIndex(i))
            continue;

        const CHandle<CDAC_NPC> hCaster = m_QueuedSpells.Key(i);
        const CountdownTimer& timer = m_QueuedSpells.Element(i);
        if (TimerTime() >= timer.m_timestamp && !IsCasterActive(hCaster))
            RemoveQueuedSpell(hCaster);
    }
}
