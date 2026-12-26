// src: RTTI CDAC_Modifier_DemonWarriorProtect_Aura (server.dll vtable slot 52 = GetAuraEntityReject);
//      host.dll units loader key "isUnderlord" (DACUnitDef +0x207).
// The protect aura skips underlords.
// Recipe: --toolset 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "include/gm1_dac_unit_def.h"
#include "../../include/source2/dac_modifier.h"

class CDAC_Modifier_DemonWarriorProtect_Aura : public CDAC_Modifier {
public:
    bool GetAuraEntityReject(CDAC_NPC* pEntity) override;
};

// server.dll:0x356720 (62 B)
bool CDAC_Modifier_DemonWarriorProtect_Aura::GetAuraEntityReject(CDAC_NPC* pEntity)
{
    const DACUnitDef* pDef = GetUnitDef(pEntity);
    bool bIsUnderlord = pDef ? pDef->m_bIsUnderlord : false;
    return !bIsUnderlord;
}
