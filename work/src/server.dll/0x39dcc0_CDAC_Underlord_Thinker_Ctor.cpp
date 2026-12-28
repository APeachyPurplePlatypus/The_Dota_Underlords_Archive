// src: RTTI CDAC_Underlord_Thinker, CDAC_ModifierManager; schema CDAC_ModifierManager
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/tier0_memalloc.h"
#include "source2/server_dac_underlord_thinker.h"
#include "source2/entity_handle_set.h"
#include "include/dac_modifier_events.h"

static_assert(k_nModifierFunctionCount == MODIFIER_FUNCTION_LAST, "one handler list index per modifierfunction");

// server.dll:0x39dcc0 (246 B)
CDAC_Underlord_Thinker::CDAC_Underlord_Thinker()
{
    m_pModifierManager = new CDAC_ModifierManager;
    SetHandleFromEntity(m_pModifierManager->m_hModifierParent, this);
}
