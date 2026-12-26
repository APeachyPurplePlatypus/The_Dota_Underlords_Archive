// src: RTTI CEnvMicrophone (class tag of server.dll:0x830670); str "Warning! Can't specify mins/maxs for point entities! (%s)\n";
//      Source SDK envmicrophone.cpp CEnvMicrophone::Spawn (sound mask from spawnflags, sensitivity / smoothing limits, first think)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
#include "include/w167_env_microphone.h"

// server.dll:0x830670
void CEnvMicrophone::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        FUN_00b38390(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        FUN_00b38390(pKV, 0x158de25fu);
    }
    CBaseEntity::Spawn(pKV);

    // Build our sound type flags from our spawnflags.
    static const int nFlags[][2] = {
        { SF_MICROPHONE_SOUND_COMBAT, SOUND_COMBAT },
        { SF_MICROPHONE_SOUND_WORLD, SOUND_WORLD },
        { SF_MICROPHONE_SOUND_PLAYER, SOUND_PLAYER },
        { SF_MICROPHONE_SOUND_BULLET_IMPACT, SOUND_BULLET_IMPACT },
        { SF_MICROPHONE_SOUND_EXPLOSION, SOUND_CONTEXT_EXPLOSION },
    };

    for (int i = 0; i < sizeof(nFlags) / sizeof(nFlags[0]); i++) {
        if (m_spawnflags & nFlags[i][0]) {
            m_nSoundMask |= nFlags[i][1];
        }
    }

    if (m_flSensitivity == 0) {
        // Avoid a divide by zero in CanHearSound.
        m_flSensitivity = 1;
    } else if (m_flSensitivity > 10) {
        m_flSensitivity = 10;
    }

    m_flSmoothFactor = clamp(m_flSmoothFactor, 0.0f, 0.9f);

    if (!m_bDisabled) {
        SetNextThink((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.1f, nullptr);
    }
}
