// src: RTTI .?AVCDAC_ModifierManager@@ (schema CDAC_ModifierManager, sizeof 0x140); 36 call sites in 24 functions pass
//      the unit's manager and a modifierfunction and read a CUtlVector of 16-byte handler entries from the result.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_underlord_thinker.h"

// server.dll:0x298f20 (288 B, 4 chunks)
// guess: name. The handler list of one modifierfunction; the first request for a function appends an empty list and
// stores its index in the per-function byte map (0xff = none).
CUtlVector<ModifierFunctionHandler_t>& CDAC_ModifierManager::GetFunctionHandlers(int nFunction)
{
    uint8_t iList = m_iFunctionHandlerList[nFunction];
    if (iList == 0xff) {
        iList = m_vecFunctionHandlers.AddToTail();
        m_iFunctionHandlerList[nFunction] = iList;
    }
    return m_vecFunctionHandlers[iList];
}
