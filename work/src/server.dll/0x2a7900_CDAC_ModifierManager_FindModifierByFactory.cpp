// src: disassembly server.dll:0x2a7900; schema CDAC_ModifierManager::m_modifierlist, CDAC_Modifier::m_class, m_hCaster;
//      callers server.dll:0x298c50 (FindModifierByName) and 0x2a42d0 (aura units)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_caster_handle.h"
#include "include/nc1_dac_npc_callees.h"
#include "source2/server_dac_ability_cast.h"
#include <string.h>

// src: public Source SDK game/shared/shareddefs.h
inline bool FStrEq(const char* sz1, const char* sz2) { return sz1 == sz2 || strcmp(sz1, sz2) == 0; }

// server.dll:0x2a7900 (349 B). Several names can share one factory; such a modifier answers slot 76 and its name must match too.
CDAC_Modifier* FUN_2a7900(CDAC_ModifierManager* pManager, IModifierFactory* pFactory, const char* pszModifierName, CBaseEntity* pCaster)
{
    for (int i = 0; i < pManager->m_modifierlist.Count(); ++i) {
        CDAC_Modifier* pModifier = DAC_GetModifier(pManager, i, false);
        if (!pModifier || pModifier->m_pFactory != pFactory)
            continue;
        if (pCaster && GetCasterUnit(pModifier) != pCaster)
            continue;
        if (!pModifier->Unk_76() || FStrEq(pModifier->m_class.String(), pszModifierName))
            return pModifier;
    }
    return nullptr;
}
