// src: public Source SDK game/shared/stringregistry.cpp CStringRegistry::GetStringText; its only caller is
//      CSoundscapeSystem::LoadSoundscapeFile (server.dll:0x960ac7).
#include "source2/server_soundscape_system.h"

// server.dll:0xa57bc0 (312 B)
const char* CStringRegistry::GetStringText(int stringID) const {
    for (unsigned short index = m_pStringList->First(); index != m_pStringList->InvalidIndex(); index = m_pStringList->Next(index)) {
        if ((*m_pStringList)[index] == stringID)
            return m_pStringList->GetElementName(index);
    }
    return nullptr;
}
