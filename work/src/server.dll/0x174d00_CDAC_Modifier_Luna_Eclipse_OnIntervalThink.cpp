// src: RTTI (.?AVCDAC_Modifier_Luna_Eclipse@@ in server.dll);
//      reuses work/include/source2/server_dac_modifier_jull_happyhour.h and server_dac_particlemgr.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_Luna_Eclipse::OnIntervalThink (server.dll:0x174d00, 98 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_jull_happyhour.h"
#include "../../include/source2/server_dac_particlemgr.h"

void DAC_Modifier_Destroy(CDAC_Modifier* pMod, bool bImmediate); // src: server.dll:0x2a2d00

class CDAC_Modifier_Luna_Eclipse : public CDAC_Modifier {
public:
    void OnIntervalThink();  // server.dll:0x174d00 (guess: name from beam counter + destroy)
    void SpawnEclipseBeam(); // server.dll:0x174d70

    int32_t m_nAbilityLevel;    // +0x840
    int32_t m_nBeamDamage;      // +0x844
    int32_t m_nTotalBeams;      // +0x848 (guess: max beam count)
    float m_flBeamInterval;     // +0x84c
    float m_flRadius;           // +0x850
    float m_flDuration;         // +0x854
    int32_t m_nReserved58;      // +0x858
    int32_t m_nReserved5c;      // +0x85c
    int32_t m_nReserved60;      // +0x860
    int32_t m_nReserved64;      // +0x864
    int32_t m_nBeamsSpawned;    // +0x868 (guess: current beam count)
    ParticleIndex_t m_nFXIndex; // +0x86c (guess: active eclipse particle)
};
static_assert(offsetof(CDAC_Modifier_Luna_Eclipse, m_nTotalBeams) == 0x848, "m_nTotalBeams");
static_assert(offsetof(CDAC_Modifier_Luna_Eclipse, m_nBeamsSpawned) == 0x868, "m_nBeamsSpawned");
static_assert(offsetof(CDAC_Modifier_Luna_Eclipse, m_nFXIndex) == 0x86c, "m_nFXIndex");

// server.dll:0x174d00 (98 B)
void CDAC_Modifier_Luna_Eclipse::OnIntervalThink() {
    ++m_nBeamsSpawned;
    if (m_nBeamsSpawned >= m_nTotalBeams) {
        DAC_Modifier_Destroy(this, false);
        if (m_nFXIndex.m_Data != 0xffffffff) {
            g_pDACParticleManager->DestroyParticle(m_nFXIndex, false);
            m_nFXIndex.m_Data = 0xffffffff;
        }
    } else {
        SpawnEclipseBeam();
    }
}
