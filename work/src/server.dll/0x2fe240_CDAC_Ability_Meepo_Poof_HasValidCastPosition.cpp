// src: RTTI .?AVCDAC_Ability_Meepo_Poof@@ slot 221; disassembly server.dll:0x2fe240
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/tier1/keyvalues.h"
#include "source2/mathlib/vector_compare.h"

extern Vector g_vecInvalidPosition;                           // src: server.dll:0x1134bf0 (FLT_MAX in each component)

// src: guess - the same block follows GetCastTargetPosition at server.dll:0x2c2500 (twice) and 0x2fe240: a position on the board has no height
static inline void SetCastPosition(CDAC_Ability* pAbility, Vector vecPosition)
{
    pAbility->m_vCastPosition = vecPosition;
    if (vecPosition != g_vecInvalidPosition)
        pAbility->m_vCastPosition.z = 0.0f;
}

class CDAC_Ability_Meepo_Poof : public CDAC_Ability {
public:
    bool HasValidCastPosition() override;
    bool CheckCastCondition() override;
};

// server.dll:0x2fe240 (141 B, slot 221)
bool CDAC_Ability_Meepo_Poof::HasValidCastPosition()
{
    if (!CDAC_Ability_Meepo_Poof::CheckCastCondition())
    {
        SetCastPosition(this, GetCastTargetPosition());
        return CDAC_Ability_Meepo_Poof::CheckCastCondition();
    }
    return true;
}
