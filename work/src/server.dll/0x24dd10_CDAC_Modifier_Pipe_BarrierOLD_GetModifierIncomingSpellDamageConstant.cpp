// src: RTTI CDAC_Modifier_Pipe_BarrierOLD (base CDAC_Modifier; vtable server.dll:0xd5a840);
//      str "barrier_amount" (OnCreated FUN_24db20), "barrier_block" (OnRefresh FUN_24dcd0)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "source2/server_dac_modifier_barriers.h"

// src: FUN_2a2d00 (ends the modifier; signature as in work/src/server.dll/include/w189_dac_modifier_decls.h)
void FUN_2a2d00(CDAC_Modifier* pModifier, bool bFlag);

// src: schema enum modifierfunction MODIFIER_PROPERTY_INCOMING_SPELL_DAMAGE_CONSTANT (+0x258); registered by the class's
//      vtable slot 75
CModifierFunctionResult CDAC_Modifier_Pipe_BarrierOLD::GetModifierIncomingSpellDamageConstant(const CModifierParams& params)
{
    float flDamage = params.fDamage;
    if (flDamage >= m_nBarrierRemaining) {
        FUN_2a2d00(this, false);
        return -m_nBarrierRemaining;
    }
    m_nBarrierRemaining = (int)(m_nBarrierRemaining - flDamage);
    return -flDamage;
}
