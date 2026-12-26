// src: RTTI CDAC_Modifier_Puzzle_ForceKillCount (base CDAC_Modifier; vtable server.dll:0xdbef70);
//      str "kills" (OnCreated server.dll:0x2f2eb0), "modifier_brawny", "modifier_refresh", "stack_count", "duration"
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x2f3160).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/tier1/keyvalues.h"

// server.dll:0x298c50: finds a modifier by name on a unit's modifier manager (same declaration as
// Server_DACFindModifierByName in work/include/source2/server_dac_modifier_combat_ops.h).
CDAC_Modifier* FUN_298c50(CDAC_ModifierManager* pManager, const char* pszName, CDAC_NPC* pCaster);
// server.dll:0x2a42d0 (466 B) is the non-virtual member CDAC_Modifier::FUN_2a42d0 of dac_modifier.h.

class CDAC_Modifier_Puzzle_ForceKillCount : public CDAC_Modifier {
public:
    int32_t m_nKills; // +0x840 str "kills"
    CModifierFunctionResult OnCombatStart(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Puzzle_ForceKillCount, m_nKills) == 0x840, "m_nKills");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_COMBAT_START (+0x788); registered by FUN_2f3160
// server.dll:0x2f3170 (261 B): refreshes the parent's "modifier_brawny" with its current stack count and duration
CModifierFunctionResult CDAC_Modifier_Puzzle_ForceKillCount::OnCombatStart(const CModifierParams& params)
{
    CDAC_Modifier* pBrawny = FUN_298c50(LookupModifierParent(this)->m_pModifierManager, "modifier_brawny", nullptr);
    if (pBrawny) {
        KeyValues kv("modifier_refresh");
        kv.SetInt("stack_count", pBrawny->m_iStackCount);
        kv.SetInt("duration", (int)pBrawny->GetDuration());
        pBrawny->FUN_2a42d0(&kv, nullptr, nullptr);
    }
    return 0.0f;
}
