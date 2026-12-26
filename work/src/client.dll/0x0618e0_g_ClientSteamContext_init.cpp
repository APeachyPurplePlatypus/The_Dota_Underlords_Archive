// src: RTTI CClientSteamContext (client.dll:0x0618e0, 260 B)

#include "../../include/source2/client_steam_context.h"

CClientSteamContext::CClientSteamContext()
    : m_cbServersDisconnected(this, &CClientSteamContext::OnSteamServersDisconnected),
      m_cbServerConnectFailure(this, &CClientSteamContext::OnSteamServerConnectFailure),
      m_cbServersConnected(this, &CClientSteamContext::OnSteamServersConnected),
      m_nObserverCount(0),
      m_pObservers(nullptr),
      m_pObserverAlloc(nullptr) {
    m_bActive = false;
    m_bLoggedOn = false;
    m_nState11A = 0;
    m_nUniverseCached = 0;
}

CClientSteamContext g_ClientSteamContext; // src: client.dll:0x10c9d10
