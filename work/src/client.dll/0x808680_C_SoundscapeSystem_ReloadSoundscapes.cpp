// src: str "C_SoundscapeSystem::InitGlobalSoundscapes" in c_soundscape.cpp:507
// GameInit already records its call under the shared header name ReloadSoundscapes.
#include "source2/client_soundscape_system.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*);
extern "C" __declspec(dllimport) void Warning(const char*, ...);

void C_SoundscapeSystem::ReloadSoundscapes() {
    m_GlobalSoundscapes.DeleteScripts();

    const char* pszManifest = "scripts/soundscapes_manifest.txt";
    KeyValues manifest(pszManifest);
    if (filesystem->LoadKeyValues(&manifest, TYPE_SOUNDSCAPE, pszManifest, "GAME")) {
        for (KeyValues* pEntry = manifest.GetFirstSubKey(); pEntry; pEntry = pEntry->GetNextKey()) {
            if (V_stricmp_fast(pEntry->GetName(), "file") == 0) {
                LoadSoundscapeFile(pEntry->GetString(), &m_GlobalSoundscapes);
            } else {
                Warning("C_SoundscapeSystem::Init:  Manifest '%s' with bogus file type '%s', expecting 'file'\n",
                        pszManifest, pEntry->GetName());
            }
        }

        m_nGlobalSoundscapeCount = m_GlobalSoundscapes.m_Soundscapes.Count();
    } else {
        UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_soundscape.cpp",
                  507, "C_SoundscapeSystem::InitGlobalSoundscapes",
                  "Unable to load manifest file '%s'\n", pszManifest);
    }
}
