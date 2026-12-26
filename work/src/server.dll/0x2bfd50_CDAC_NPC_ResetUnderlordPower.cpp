// src: guess - CDAC_NPC underlord hype reset (fires MODIFIER_EVENT_ON_UNDERLORD_POWER_CHANGED = 0xea and clears m_fUnderlordPower);
//      schema CDAC_NPC::m_fUnderlordPower (+0x86c), CModifierParams (nPreviousPower +0x78, nCurrentPower +0x7c, hunit +0xa0);
//      callee server.dll:0x2a5700 (FireModifierEvent).

#include <math.h>
#include "source2/entity_handle_set.h"
#include "include/fire_modifier_event.h"

// server.dll:0x2bfd50 (368 B)
void ResetUnderlordPower(CDAC_NPC* pUnit)
{
    CModifierParams params;
    SetHandleFromEntity(params.hunit, pUnit);
    params.nPreviousPower = static_cast<int>(floorf(pUnit->m_fUnderlordPower));
    params.nCurrentPower = 0;
    FireModifierEvent(MODIFIER_EVENT_ON_UNDERLORD_POWER_CHANGED, params);
    pUnit->m_fUnderlordPower = 0.0f;
}
