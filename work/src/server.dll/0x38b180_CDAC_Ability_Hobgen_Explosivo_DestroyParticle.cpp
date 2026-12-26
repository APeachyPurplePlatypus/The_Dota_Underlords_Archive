// src: RTTI (.?AVCDAC_Ability_Hobgen_Explosivo@@ in server.dll);
//      reuses work/include/source2/server_dac_particlemgr.h and server_entities.h read-only
//      (CDAC_Ability sizeof 0x538; g_pDACParticleManager server.dll:0x11f6960; DestroyParticle 0x722f50).
//      disasm server.dll:0x38b180 (71 B standalone).
// Canonical recipe: area=game (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/server_dac_particlemgr.h"
#include "source2/server_entities.h"

class CDAC_Ability_Hobgen_Explosivo : public CDAC_Ability {
public:
    // src: guess - destroys tracked explosion particle index at +0x588
    void DestroyExplosionParticle();

    // fields between CDAC_Ability (0x538) and particle index (+0x588)
    CUtlVector<int32_t> m_vecRadius;   // +0x538..+0x550
    CUtlVector<int32_t> m_vecDamage;   // +0x550..+0x568
    CUtlVector<float> m_vecDelay;      // +0x568..+0x580
    uint64_t m_nState580;              // +0x580
    ParticleIndex_t m_nFXIndex;        // +0x588
};
static_assert(offsetof(CDAC_Ability_Hobgen_Explosivo, m_nFXIndex) == 0x588, "m_nFXIndex");

void CDAC_Ability_Hobgen_Explosivo::DestroyExplosionParticle() {
    if (m_nFXIndex.m_Data != 0xffffffffu) {
        g_pDACParticleManager->DestroyParticle(m_nFXIndex, true);
    }
    m_nFXIndex.m_Data = 0xffffffffu;
}
