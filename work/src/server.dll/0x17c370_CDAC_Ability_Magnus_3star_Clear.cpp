// src: RTTI CDAC_Ability_Magnus_3star, server.dll vtable slot 271 (file offset 0xcd2430).
// Spawn (0x17bef0) loads damage and radius via LoadKV3IntVector and duration via LoadKV3FloatVector.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"
#include "source2/server_dac_particlemgr.h"

class CDAC_Ability_Magnus_3star : public CDAC_Ability {
public:
    virtual void Clear(); // src: guess, first virtual after CDAC_Ability slot 270

    CUtlVector<int32_t> m_vecDamage;
    CUtlVector<float> m_vecDuration;
    CUtlVector<int32_t> m_vecRadius;
    ParticleIndex_t m_nFXIndex; // src: schema name and offset, 32-bit accesses in Clear
};
static_assert(offsetof(CDAC_Ability_Magnus_3star, m_nFXIndex) == 0x580, "m_nFXIndex");
static_assert(sizeof(CDAC_Ability_Magnus_3star) == 0x588, "Magnus ability size");

void CDAC_Ability_Magnus_3star::Clear()
{
    if (m_nFXIndex.m_Data != -1u) {
        g_pDACParticleManager->DestroyParticle(m_nFXIndex, true);
        m_nFXIndex = ParticleIndex_t();
    }
}
