// src: RTTI CDAC_Ability_ShadowFiend_Requiem (vtable server.dll:0xd0f6c0); member names from the strings its
//      recorded Spawn (server.dll:0x0f7700, work/src/tus/dac_ability_spawn_g10.cpp) loads them with ("radius",
//      "line_width_start", "line_width_end", "speed", "damage", "lines"); schema
//      CDAC_Ability_ShadowFiend_Requiem::m_nFXIndex (+0x5c8, sizeof 0x5d0); schema class ParticleIndex_t.
// OnSpellStart (server.dll:0x0f7f70, 138 B; vtable slot 245, name of the slot from str
// "CDAC_Item_BloodthornOld::OnSpellStart" server.dll:0xd4b070): releases the effect particle, then hands the per-level "lines" value to
// FUN_0f8000 (name unknown). Draft of r4 (work/cal/r4/c2/req_pv.cpp) on the shared headers: it needed
// CGameParticleManager::ReleaseParticleIndex to take the 4-byte index class by value (ab1's REQUEST, landed by hs3).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_ability_cast.h"
#include "../../include/source2/server_dac_particlemgr.h"

class CDAC_Ability_ShadowFiend_Requiem : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecRadius;         // +0x538 src: str "radius"
    CUtlVector<int32_t> m_vecLineWidthStart; // +0x550 src: str "line_width_start"
    CUtlVector<int32_t> m_vecLineWidthEnd;   // +0x568 src: str "line_width_end"
    CUtlVector<int32_t> m_vecSpeed;          // +0x580 src: str "speed"
    CUtlVector<int32_t> m_vecDamage;         // +0x598 src: str "damage"
    CUtlVector<int32_t> m_vecLines;          // +0x5b0 src: str "lines"
    ParticleIndex_t m_nFXIndex;              // +0x5c8 src: schema m_nFXIndex; schema class ParticleIndex_t

    void OnSpellStart() override; // slot 245, server.dll:0x0f7f70
    void FUN_0f8000(int32_t nLines); // server.dll:0x0f8000
};
static_assert(offsetof(CDAC_Ability_ShadowFiend_Requiem, m_vecLines) == 0x5b0, "m_vecLines");
static_assert(offsetof(CDAC_Ability_ShadowFiend_Requiem, m_nFXIndex) == 0x5c8, "m_nFXIndex");
static_assert(sizeof(CDAC_Ability_ShadowFiend_Requiem) == 0x5d0, "CDAC_Ability_ShadowFiend_Requiem size");

// src: server.dll:0x0f7f70
void CDAC_Ability_ShadowFiend_Requiem::OnSpellStart()
{
    if (m_nFXIndex.m_Data != 0xFFFFFFFFu) {
        g_pDACParticleManager->ReleaseParticleIndex(m_nFXIndex);
        m_nFXIndex.m_Data = 0xFFFFFFFFu;
    }
    FUN_0f8000(GetLevelSpecialValue(m_vecLines, m_iLevel));
}
