// src: RTTI CDACServerCore, str "dac_server_network_sendbuffersize" (server.dll:0x36fa0).
#include "source2/server_engine_dac_concommands.h"
#include "source2/interfaces/inetworksystem.h"

extern ConVar dac_server_network_sendbuffersize; // src: server.dll:0x1274660

// src: guess - slot 29 follows the IGameSystem event callback convention.
struct EventServerPollNetworking_t;

class CDACServerCore : public CAutoGameSystem {
public:
    void PollNetworkMessages(const EventServerPollNetworking_t& event);
};

// src: guess - apply the global send buffer limit and drain the server poll group.
void CDACServerCore::PollNetworkMessages(const EventServerPollNetworking_t& event)
{
    auto* network = ServerEngineCmdDetail::GetDACServerNetStats();
    int sendBufferSize = dac_server_network_sendbuffersize.GetInt();
    g_pNetworkSystem->GetSteamNetworkingUtils()->SetConfigValue(
        k_ESteamNetworkingConfig_SendBufferSize, k_ESteamNetworkingConfig_Global, 0,
        k_ESteamNetworkingConfig_Int32, &sendBufferSize);

    constexpr int messagesPerPoll = 1;
    SteamNetworkingMessage_t* message = nullptr;
    while (g_pNetworkSystem->GetSteamNetworkingSockets()->ReceiveMessagesOnPollGroup(
               network->m_hPollGroup, &message, messagesPerPoll) > 0) {
        auto* const received = message;
        network->ProcessClientMessage(received->m_identityPeer.GetSteamID().GetAccountID(),
                                      received->m_pData, received->m_cbSize);
        received->Release();
    }
}
