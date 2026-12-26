// src: RTTI (.?AVCDAC_DB_Page@@ in client.dll, vtable 0xd0f758)
//      str ("ConnectedToGame" @ 0xd19620, event "DACClientConnectionStateChanged" @ 0xe34a78)
//      disasm client.dll:0x0dbe10 (53 B)

#include <stddef.h>
#include <stdint.h>

#include "source2/client_dac_network_client.h"
#include "source2/panorama/panel2d.h"

// src: client.dll:0x0dbe10; guess: extension of CDACNetwork_Client exposing m_eConnectionState at +0xe8
class CDACNetwork_ClientWithState : public CDACNetwork_Client {
public:
    int32_t m_eConnectionState; // +0xe8 (3 = connected to game)
};
static_assert(offsetof(CDACNetwork_ClientWithState, m_eConnectionState) == 0xe8,
              "CDACNetwork_ClientWithState::m_eConnectionState");

extern CDACNetwork_ClientWithState* GetDACNetworkClient(); // src: client.dll:0x6be050

class CUI_Page : public panorama::CPanel2D {
public:
    ~CUI_Page() override;
};

class CDAC_DB_Page : public CUI_Page {
public:
    ~CDAC_DB_Page() override;

    // src: str - event "DACClientConnectionStateChanged" handler on CDAC_DB_Page (client.dll:0x0dbe10); guess: name
    bool OnClientConnectionStateChanged() {
        const bool bConnected = GetDACNetworkClient()->m_eConnectionState == 3;
        m_pPanel->SetHasClass("ConnectedToGame", bConnected);
        return true;
    }
};

// Force emission of CDAC_DB_Page::OnClientConnectionStateChanged
bool CDAC_DB_Page_OnClientConnectionStateChanged_Dispatch(CDAC_DB_Page* pPage) {
    return pPage->OnClientConnectionStateChanged();
}
