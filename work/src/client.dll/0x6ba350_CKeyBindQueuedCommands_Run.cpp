// src: RTTI .?AVCKeyBindQueuedCommands@@ (vtable client.dll:0xe44a80, slot 8); str "host_writeconfig"
//      The destructor is in 0x6ba3e0_CKeyBindQueuedCommands.cpp.
#include "source2/client_entities.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

class CKeyBindQueuedCommands : public CAutoGameSystem {
public:
    void GameActivate(const EventGameActivate_t& msg) override; // src: client.dll:0x6ba350

    void* m_pUnk10;                     // +0x10
    CUtlVector<CUtlString> m_vecCommands; // +0x18 guess: name
    bool m_bExecuted;                   // +0x30 guess: name
};

// client.dll:0x6ba350
void CKeyBindQueuedCommands::GameActivate(const EventGameActivate_t& msg) {
    if (m_bExecuted)
        return;
    const int nCount = m_vecCommands.Count();
    m_bExecuted = true;
    if (nCount) {
        for (int i = 0; i < nCount; ++i)
            g_pEngineClient->ClientCmd(m_vecCommands[i].Get());
        g_pEngineClient->ClientCmd("host_writeconfig");
    }
}
