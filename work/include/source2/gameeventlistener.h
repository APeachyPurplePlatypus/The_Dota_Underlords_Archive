#pragma once
// src: RTTI (.?AVCGameEventListener@@, .?AVIGameEventListener2@@ in client.dll & server.dll;
//      client.dll:0x0ed420, 0x816d00, 0x7ff650)
// Canonical Source 2 CGameEventListener header built on work/include/source2/gameeventmanager.h.

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"

extern IGameEventManager2* g_pGameEventManager2; // src: client.dll:0x118d6a0

class CGameEventListener : public IGameEventListener2 {
public:
    CGameEventListener() : m_bRegisteredForEvents(false) {}

    void ListenForGameEvent(const char* pszEventName);

    void StopListeningForAllEvents() {
        if (m_bRegisteredForEvents) {
            if (g_pGameEventManager2) {
                g_pGameEventManager2->RemoveListener(this);
            }
            m_bRegisteredForEvents = false;
        }
    }

    virtual ~CGameEventListener() override {
        StopListeningForAllEvents();
    }

    bool m_bRegisteredForEvents; // +0x08
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");
