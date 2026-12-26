// src: host.dll:0x1e8440..0x1e8552 (CGameSystemEventDispatcher::RegisterEventListener)
// Reconstructed Source 2 Translation Unit: CGameSystemEventDispatcher::RegisterEventListener.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/host_gamesystem_events.h"

void CGameSystemEventDispatcher::RegisterEventListener(int nEventIndex, void* pListener) { // src: host.dll:0x1e8440 (274B, 3 chunks)
    int nNeeded = nEventIndex + 1;
    if (m_pListeners->m_Size < nNeeded) {
        m_pListeners->InsertMultipleBefore(m_pListeners->m_Size, nNeeded - m_pListeners->m_Size);
    }
    m_pListeners->m_pVectors[nEventIndex].AddToTail(pListener);
}

void CGameSystemEventDispatcher::UnregisterEventListener(void* pListener) { // src: guess - host.dll:0x1e8560 (201 B)
    int nEvents = m_pListeners->m_Size;
    for (int i = 0; i < nEvents; ++i) {
        m_pListeners->m_pVectors[i].FindAndRemove(pListener);
    }
}
