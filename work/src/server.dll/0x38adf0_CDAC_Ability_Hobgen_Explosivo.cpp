// src: RTTI - CDAC_Ability_Hobgen_Explosivo, server.dll:0x38adf0
#include "../../include/source2/server_abilities.h"

// src: guess - same activation sequence as CDAC_Ability_Underlord::ActivateAbility,
// followed by a cast target refresh.
void CDAC_Ability_Hobgen_Explosivo::ActivateAbility() {
    // src: guess - m_pfnThink receives this in RCX, as in OnSummonThink.
    void (*pfnReset)(CBaseEntity*);
    memcpy(&pfnReset, &m_pfnThink, sizeof(pfnReset));
    if (pfnReset) {
        pfnReset(this);
    }
    float flCurTime;
    if (!gpGlobals) {
        flCurTime = 0.0f;
    } else {
        flCurTime = gpGlobals->GetCurTime();
    }
    DAC_BaseEntity_SetThink(this, DAC_Ability_ThinkCallback, flCurTime, 0xa8d44694u, nullptr);
    if (gpGlobals->m_nTickCount >= g_pDACGameRulesAbilities->m_nCombatStartTick) {
        OnCombatThink();
    }
    RefreshCastTarget();
}
