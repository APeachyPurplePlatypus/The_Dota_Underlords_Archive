// src: RTTI CDAC_Modifier_WildRumpus (bases CDAC_Modifier_Talent_Anessix, CDAC_Modifier_Talent, CDAC_Modifier;
//      vtable server.dll:0xdd37f8)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x350340, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_modifier_wild_rumpus.h"
#include "../../include/source2/server_dac_particlemgr.h"

// src: schema enum modifierfunction MODIFIER_EVENT_ON_STATE_CHANGED (+0x5d8); registered by FUN_350340
// server.dll:0x3502d0 (107 B)
CModifierFunctionResult CDAC_Modifier_WildRumpus::OnStateChanged(const CModifierParams& params)
{
    if (m_nParticleIndex == -1)
        return 0.0f;
    bool bActive = FUN_34fce0();
    if (bActive == m_bParticleDrawn)
        return 0.0f;
    g_pDACParticleManager->SetParticleShouldDraw(m_nParticleIndex, bActive);
    m_bParticleDrawn = bActive;
    return 0.0f;
}
