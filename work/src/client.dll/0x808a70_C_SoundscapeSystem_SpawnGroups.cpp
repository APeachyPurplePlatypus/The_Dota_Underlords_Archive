// src: RTTI .?AVC_SoundscapeSystem@@ (vtable client.dll:0xe78740, slots 17 and 18); str "scripts/soundscapes_%s.txt".
// Per spawn group soundscape files: activation and unload.
// The shipped code calls the module's out-of-line sized operator delete (client.dll:0xacbeb0).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_soundscape_system.h"

void C_SoundscapeSystem::OnSpawnGroupActivated(const unsigned int& hSpawnGroup) {
    int nIndex = m_SpawnGroupSoundscapes.FindKey(hSpawnGroup);
    if (nIndex != m_SpawnGroupSoundscapes.InvalidIndex()) {
        m_pActiveSoundscapes = m_SpawnGroupSoundscapes[nIndex];
        m_nActiveSoundscapeCount = m_pActiveSoundscapes->m_Soundscapes.Count();
    } else {
        m_pActiveSoundscapes = nullptr;
        m_nActiveSoundscapeCount = 0;
    }
}

void C_SoundscapeSystem::OnSpawnGroupUnload(const SpawnGroupMessage_t* pMessage) {
    int nIndex = m_SpawnGroupSoundscapes.FindKey(pMessage->m_hSpawnGroup);
    if (nIndex == m_SpawnGroupSoundscapes.InvalidIndex())
        return;

    if (m_pActiveSoundscapes == m_SpawnGroupSoundscapes[nIndex]) {
        m_pActiveSoundscapes = nullptr;
        m_nActiveSoundscapeCount = 0;
    }

    SoundscapeInfo_t* pInfo = m_SpawnGroupSoundscapes[nIndex];
    pInfo->m_Soundscapes.RemoveAll();
    int nScripts = pInfo->m_SoundscapeScripts.Count();
    for (int i = 0; i < nScripts; i++)
        pInfo->m_SoundscapeScripts[i]->deleteThis();
    pInfo->m_SoundscapeScripts.RemoveAll();

    delete m_SpawnGroupSoundscapes[nIndex];
    m_SpawnGroupSoundscapes.RemoveAt(nIndex);
}

void C_SoundscapeSystem::LoadSoundscapeFile(const char* pszFileName, SoundscapeInfo_t* pInfo) {
    KeyValues* pScript = new KeyValues(pszFileName);
    if (filesystem->LoadKeyValues(pScript, TYPE_SOUNDSCAPE, pszFileName, "GAME")) {
        for (KeyValues* pKeys = pScript; pKeys; pKeys = pKeys->GetNextKey()) {
            if (pKeys->GetFirstSubKey())
                pInfo->m_Soundscapes.AddToTail(pKeys);
        }
        pInfo->m_SoundscapeScripts.AddToTail(pScript);
    } else {
        pScript->deleteThis();
    }
}
