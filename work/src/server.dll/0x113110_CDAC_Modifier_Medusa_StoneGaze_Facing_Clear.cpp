// src: RTTI CDAC_Modifier_Medusa_StoneGaze_Facing, slot 71 at server.dll raw file offset 0xd1dbb0.
// src: str OnCreated (0x111da0) reads the ability keys and starts the face timer.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/dac_modifier.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/server_timers.h"

class CDAC_Modifier_Medusa_StoneGaze_Facing : public CDAC_Modifier {
public:
    void OnDestroy() override; // src: guess, CDAC_Modifier slot 71

    float m_flFaceDuration;
    float m_flStoneDuration;
    float m_flBonusPhysicalDamage;
    float m_flDuration;
    float m_flVisionCone;
    int m_nSlow;
    float m_flFacingTime; // src: guess, compared with face_duration at 0x112cc4
    CountdownTimer m_FaceTimer;
    int m_nUnknown870;
    ParticleIndex_t m_nFacingParticle; // src: guess, assigned at 0x112bef
};
static_assert(offsetof(CDAC_Modifier_Medusa_StoneGaze_Facing, m_nFacingParticle) == 0x874, "particle index");

void CDAC_Modifier_Medusa_StoneGaze_Facing::OnDestroy()
{
    if (m_nFacingParticle.m_Data != -1u) {
        g_pDACParticleManager->DestroyParticle(m_nFacingParticle, false);
        m_nFacingParticle = ParticleIndex_t();
    }
}
