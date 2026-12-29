// src: RTTI CBasePlayer (server.dll vtable slot 442, shared by CDACPlayer); public Source SDK
//      game/server/player.cpp CBasePlayer::UpdatePlayerSound() + game/server/soundent.cpp
//      CSoundEnt::SoundPointerForIndex() / ClientSoundIndex().
#include "source2/server_entities.h"
#include "source2/server_soundent.h"
#include "source2/mathlib/vector_inlines.h"

extern CSoundEnt* g_pSoundEnt; // src: server.dll:0x12ba960; public Source SDK soundent.cpp

enum {
    FL_ONGROUND = 1 << 0,
    FL_NOTARGET = 1 << 15,
};
enum {
    EFL_DIRTY_ABSVELOCITY = 1 << 12,
};
enum {
    IN_JUMP = 1 << 1,
};

static inline int ClientSoundIndex(const CBaseEntity* pClient)
{
    int iReturn;
    if (pClient) {
        CEntityIndex idx = pClient->GetEntityIndex();
        iReturn = idx.Get() - 1;
    } else {
        iReturn = -1;
    }
    return iReturn;
}

static inline CSound* SoundPointerForIndex(int iIndex)
{
    if (!g_pSoundEnt)
        return nullptr;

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

// server.dll:0x8e69d0 (408 B: 133 B + 32 B + 243 B chained)
void CBasePlayer::UpdatePlayerSound()
{
    int iBodyVolume;
    int iVolume;
    CSound* pSound;

    pSound = SoundPointerForIndex(ClientSoundIndex(this));

    if (!pSound) {
        Msg("Client lost reserved sound!\n");
        return;
    }

    if (m_fFlags & FL_NOTARGET) {
        pSound->m_iVolume = 0;
        return;
    }

    // now figure out how loud the player's movement is.
    if (m_fFlags & FL_ONGROUND) {
        if (IsEFlagSet(EFL_DIRTY_ABSVELOCITY)) {
            CalcAbsoluteVelocity();
        }
        iBodyVolume = (int)m_vecAbsVelocity.Length();

        // clamp the noise that can be made by the body, in case a push trigger,
        // weapon recoil, or anything shoves the player abnormally fast.
        if (iBodyVolume > 512) {
            iBodyVolume = 512;
        }
    } else {
        iBodyVolume = 0;
    }

    if (m_nButtons & IN_JUMP) {
        iBodyVolume += 100;
    }

    // convert player move speed and actions into sound audible by monsters.
    m_iTargetVolume = iBodyVolume;

    iVolume = pSound->m_iVolume;

    // now, if the player's current sound volume is less than target volume, set it immediately.
    // Otherwise, decay it towards target volume.
    if (m_iTargetVolume > iVolume) {
        iVolume = m_iTargetVolume;
    } else if (m_iTargetVolume < iVolume) {
        iVolume -= gpGlobals->m_flFrameTime * 250.0f;

        if (iVolume < m_iTargetVolume) {
            iVolume = 0;
        }
    }

    pSound->SetSoundOrigin(m_pGameSceneNode->GetAbsOrigin());
    pSound->m_iVolume = iVolume;
    pSound->m_iType = SOUND_PLAYER;
}
