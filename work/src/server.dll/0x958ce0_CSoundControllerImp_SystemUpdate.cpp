// src: RTTI .?AVCSoundControllerImp@@ (server.dll:0xf7c340 slots 1 & 4, client.dll:0xe9d510 slots 1 & 4);
//      public Source SDK 2013 game/shared/soundenvelope.cpp CSoundControllerImp::SystemUpdate and CommandClear.
//      Matched via local MSVC permuter / near-miss registry.
// Area game: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/server_sound_patch.h"

// server.dll:0x958ce0, client.dll:0x89a600 (536 B, 3 chunks)
// Deals with the commands that are due and updates the playing sounds
void CSoundControllerImp::SystemUpdate() {
    ISoundTimeSource* pTime = &g_SoundTimeSource;
    float time = pTime->GetCurrentTime();
    float deltaTime = time - m_flLastTime;
    m_flLastTime = time;

    // handle clock resets
    if (deltaTime < 0)
        deltaTime = 0;

    while (m_commandList.Count()) {
        CSoundEnvelopeCmd* pCmd = m_commandList.ElementAtHead();
        if (time < pCmd->m_flTime)
            break;
        m_commandList.RemoveAtHead();
        ProcessCommand(pCmd);
        g_SoundEnvelopePool.Free(pCmd);
    }

    // Because this loop goes from the end to the beginning, fast removal inside it is fine
    for (int i = m_soundList.Count() - 1; i >= 0; i--) {
        CSoundPatch* pNode = m_soundList[i];
        if (!pNode->Update(time, deltaTime)) {
            pNode->m_shutdownTime = 0;
            m_soundList.FastRemove(i);
        }
    }
}

// server.dll:0x958f00, client.dll:0x89a820 (328 B, 3 chunks)
// Clears all commands for a sound from the queue
void CSoundControllerImp::CommandClear(CSoundPatch* pSound) {
    for (int i = m_commandList.Count() - 1; i >= 0; i--) {
        if (m_commandList.Element(i)->m_pPatch == pSound) {
            CSoundEnvelopeCmd* pCmd = m_commandList.Element(i);
            m_commandList.RemoveAt(i);
            g_SoundEnvelopePool.Free(pCmd);
        }
    }
}
