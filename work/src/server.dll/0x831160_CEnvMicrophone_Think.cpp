// src: RTTI (.?AVCEnvMicrophone@@ in server.dll, slot 123 / Think);
//      public Source SDK game/server/envmicrophone.cpp (CEnvMicrophone::Think) & soundent.cpp (SoundPointerForIndex);
//      str ("SoundPointerForIndex() - Index too large!\n" @ 0xf75128, "SoundPointerForIndex() - Index < 0!\n" @ 0xf75158);
//      globals: g_pSoundEnt (0x12ba960), gpGlobals (0x125e630);
//      callees: CEnvMicrophone::CanHearSound (0x830ef0), VariantToFloat (0x3c2130),
//               CEntityIOOutput::FireOutputInternal (0xb34c20), CBaseEntity::SetNextThink (0x3a5ac0).
// Reconstructed Source 2 server CEnvMicrophone::Think (server.dll:0x831160, 753 B, 5 chained chunks).
// Compiler: MSVC 14.29.30148 (`--profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <math.h>
#include "source2/server_env_microphone.h"
#include "source2/server_soundent.h"

extern CSoundEnt* g_pSoundEnt; // src: server.dll:0x12ba960; public Source SDK soundent.cpp

static inline int SoundEnt_ActiveList() {
    if (!g_pSoundEnt) {
        return SOUNDLIST_EMPTY;
    }
    return g_pSoundEnt->m_iActiveSound;
}

static inline CSound* SoundEnt_SoundPointerForIndex(int iIndex) {
    if (!g_pSoundEnt) {
        return nullptr;
    }
    if (iIndex > (MAX_WORLD_SOUNDS_MP - 1)) {
        Msg("SoundPointerForIndex() - Index too large!\n");
        return nullptr;
    }
    if (iIndex < 0) {
        Msg("SoundPointerForIndex() - Index < 0!\n");
        return nullptr;
    }
    return &g_pSoundEnt->m_SoundPool[iIndex];
}

// server.dll:0x831160 (753 B, 5 chunks)
void CEnvMicrophone::Think() {
    int iSound = SoundEnt_ActiveList();
    bool bHearSound = false;
    float flMaxVolume = 0.0f;

    while (iSound != SOUNDLIST_EMPTY) {
        CSound* pCurrentSound = SoundEnt_SoundPointerForIndex(iSound);
        if (pCurrentSound) {
            if (pCurrentSound->SoundType() & m_nSoundMask) {
                float flVolume = 0.0f;
                if (CanHearSound(pCurrentSound, flVolume)) {
                    if (flVolume > flMaxVolume) {
                        flMaxVolume = flVolume;
                        bHearSound = true;
                    }
                }
            }
        }
        iSound = pCurrentSound->m_iNext;
    }

    if (bHearSound) {
        m_OnHeardSound.FireOutput(this, this);
    }

    if (flMaxVolume != m_SoundLevel.Get()) {
        if (fabsf(flMaxVolume - m_SoundLevel.Get()) < 0.005f) {
            m_SoundLevel.Set(flMaxVolume, this, this);
        } else {
            float flSmoothed = m_flSmoothFactor * m_SoundLevel.Get() + (1.0f - m_flSmoothFactor) * flMaxVolume;
            m_SoundLevel.Set(flSmoothed, this, this);
        }
    }

    SetNextThink((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.1f, CUtlStringToken());
}
