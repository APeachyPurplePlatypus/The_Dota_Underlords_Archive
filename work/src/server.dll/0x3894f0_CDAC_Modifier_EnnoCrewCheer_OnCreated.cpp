// src: RTTI CDAC_Modifier_EnnoCrewCheer (base CDAC_Modifier; vtable server.dll:0xe02770 slot 68); str "modifier_enno_crew_cheer"
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/dac_npc_modifiers.h"

class CDAC_Modifier_EnnoCrewCheer : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x3894f0 (133 B): the parent drops its target, then the modifier thinks every frame starting now.
void CDAC_Modifier_EnnoCrewCheer::OnCreated(KeyValues* pKV)
{
    GetModifierParent(this)->ClearCurrentEnemy();
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();
}
