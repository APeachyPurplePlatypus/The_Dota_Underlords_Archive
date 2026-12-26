// src: RTTI CDAC_Modifier_EnthrallVictim (CDAC_Modifier vtable slot 70, +0x230).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w184_dac_entity_lookup.h"

// server.dll:0x2bce50 (72 B + chunks): unit update called on a CDAC_NPC (checks m_iHealth > 0 first).
void FUN_2bce50(CDAC_NPC* pUnit);

// ---- CDAC_Modifier_EnthrallVictim (server.dll:0x34f760, 231 B) ----
class CDAC_Modifier_EnthrallVictim : public CDAC_Modifier {
public:
    void FUN_34f760(); // vtable slot 70 (+0x230)
};

void CDAC_Modifier_EnthrallVictim::FUN_34f760()
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (pParent && pParent->IsAlive())
        FUN_2bce50(GetModifierParent(this));
}
