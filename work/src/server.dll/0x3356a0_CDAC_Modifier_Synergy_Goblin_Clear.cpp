// src: RTTI CDAC_Modifier_Synergy_Goblin, server.dll vtable 0xdca768 slot 71.
// src: str OnCreated (0x334dd0) reads armor_bonus, armor_bonus_disadvantage,
// hp_regen and hp_regen_disadvantage into the four per-level vectors.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "include/i2_dac_modifier_synergy.h"
#include "source2/server_dac_particlemgr.h"

class CDAC_Modifier_Synergy_Goblin : public CDAC_Modifier_Synergy {
public:
    void OnDestroy() override; // src: guess - CDAC_Modifier slot 71

    CUtlVector<int32_t> m_vecArmorBonus;
    CUtlVector<int32_t> m_vecArmorBonusDisadvantage;
    CUtlVector<int32_t> m_vecHpRegen;
    CUtlVector<int32_t> m_vecHpRegenDisadvantage;
    bool m_bDisadvantage;
    ParticleIndex_t m_nParticleIndex; // src: guess - passed to DestroyParticle at 0x3356c2
};
static_assert(offsetof(CDAC_Modifier_Synergy_Goblin, m_nParticleIndex) == 0x8b4, "particle index");

void CDAC_Modifier_Synergy_Goblin::OnDestroy()
{
    if (m_nParticleIndex.m_Data != -1u) {
        g_pDACParticleManager->DestroyParticle(m_nParticleIndex, false);
        m_nParticleIndex = ParticleIndex_t();
    }
}
