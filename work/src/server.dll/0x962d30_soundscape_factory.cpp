// src: RTTI - CGameSystemReallocatingFactory<CSoundscapeSystem, CSoundscapeSystem>
#include "source2/server_soundscape_system.h"

CSoundscapeSystem::CSoundscapeSystem()
{
    m_ById.SetLessFunc(SoundscapeIdLess);
    m_nSoundscapes = 0;
    m_nActiveCount = 0;
    m_pCurrent = nullptr;
    m_activeIndex = 0;
    m_bEntitiesChanged = false;
    m_nLastIndex = -1;
}

template CSoundscapeSystem* CGameSystemReallocatingFactory<CSoundscapeSystem>::CreateGameSystem();
