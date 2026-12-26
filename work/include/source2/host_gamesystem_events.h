#pragma once
// src: host.dll:0x1e8440..0x1e8552 (CGameSystemEventDispatcher::RegisterEventListener);
//      RTTI (.?AVCGameSystemEventDispatcher@@)
// Reconstructed Source 2 header: host_gamesystem_events.h (standalone host.dll header).

#include <stddef.h>
#include <stdint.h>

#include "tier1/utlvector.h"

struct CGameSystemEventListenerTable {
    int32_t m_Size;
    CUtlVector<void*>* m_pVectors;

    void InsertMultipleBefore(int nElem, int nNum); // src: host.dll:0x1ea8e0
};

// src: RTTI .?AVCGameSystemEventDispatcher@@ (host.dll:0x1e8440)
class CGameSystemEventDispatcher {
public:
    // the vtable (host.dll:0x33e2a8, server.dll:0xe26cf0) has these two slots and no destructor
    virtual void RegisterEventListener(int nEventIndex, void* pListener); // slot 0, src: host.dll:0x1e8440 (274B, 3 chunks)
    virtual void UnregisterEventListener(void* pListener);                // slot 1, src: guess - host.dll:0x1e8560 (201 B)

    CGameSystemEventListenerTable* m_pListeners; // +0x08
};
static_assert(offsetof(CGameSystemEventDispatcher, m_pListeners) == 0x08, "CGameSystemEventDispatcher::m_pListeners");
