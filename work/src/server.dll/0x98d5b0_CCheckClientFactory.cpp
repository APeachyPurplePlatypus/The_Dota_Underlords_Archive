// src: RTTI - server.dll CCheckClient vtable 0xf85ae8, factory CreateGameSystem 0x98d5b0.
#include "source2/entity_common.h"

class CCheckClient : public CAutoGameSystem {
public:
    CCheckClient() : m_Visibility(m_PVS, sizeof(m_PVS)) {}
    void SetGameSystemGlobal(IGameSystem* pSystem) override; // slot 35

private:
    // src: guess - visibility cache. The factory binds the buffer at +0x218
    // to 512 bytes of inline storage beginning at +0x11.
    bool m_bPVSValid;
    unsigned char m_PVS[512];
    struct VisibilityBuffer {
        VisibilityBuffer(unsigned char* buffer, int bytes)
            : data(buffer), capacity(bytes), flags(0), size(0) {}

        unsigned char* data;
        int capacity;
        int flags;
        int size;
    } m_Visibility;

    // src: guess - 0x98b8e0 resolves the first handle, updates the second
    // and schedules the next check seven ticks ahead.
    CBaseHandle m_hLastClient;
    CBaseHandle m_hCheckClient;
    int m_nNextCheckTick;
};
static_assert(sizeof(CCheckClient) == 0x240, "CCheckClient allocation size");

template CCheckClient* CGameSystemReallocatingFactory<CCheckClient>::CreateGameSystem();
