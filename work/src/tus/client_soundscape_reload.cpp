// Loading and unloading of all soundscape files of the client.
// src: RTTI .?AVC_SoundscapeSystem@@ (vtable client.dll:0xe78740). The shipped code calls the module's out-of-line sized
//      operator delete (client.dll:0xacbeb0). The maps are walked in key order.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_soundscape_system.h"

// client.dll:0x808e60 (765 B)
void C_SoundscapeSystem::UnloadSoundscapes() {
    StopSounds();
    m_GlobalSoundscapes.DeleteScripts();
    FOR_EACH_MAP(m_SpawnGroupSoundscapes, i) {
        m_SpawnGroupSoundscapes[i]->DeleteScripts();
        delete m_SpawnGroupSoundscapes[i];
    }
    m_SpawnGroupSoundscapes.RemoveAll();
}

// client.dll:0x808b50 (341 B)
void C_SoundscapeSystem::FlushSoundscapes() {
    StopSounds();
    ReloadSoundscapes();
    FOR_EACH_MAP(m_SpawnGroupSoundscapes, i) { LoadSpawnGroupSoundscapes(m_SpawnGroupSoundscapes.Key(i)); }
    if (m_pActiveSoundscapes)
        m_nActiveSoundscapeCount = m_pActiveSoundscapes->m_Soundscapes.Count();
}
