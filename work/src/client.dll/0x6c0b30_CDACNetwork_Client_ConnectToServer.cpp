// src: str "CDACNetwork_Client::ConnectToServer"
#include <string.h>
#include "source2/client_dac_network_client.h"
#include "source2/steamnetworkingtypes.h"
#include "include/w208_netadr.h"

extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log

extern int g_LogChanNetwork; // src: client.dll:0x11539e8; guess: name

// guess: name of the class. The object is the one 0x6c0950 closes connections on (its slot 62).
class INetworkSystemSockets {
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual ISteamNetworkingSockets* GetSteamNetworkingSockets() = 0; // slot 60 (+0x1e0) guess: name
};
extern INetworkSystemSockets* g_pNetworkSystem; // src: client.dll:0x111bde0

// client.dll:0x6c0b30
void CDACNetwork_Client::ConnectToServer(CSteamID steamIDServer, const netadr_s& adrServer) {
    DisconnectFromServer(2003, "CDACNetwork_Client::ConnectToServer");
    if (adrServer.IsValid()) {
        if (LoggingSystem_IsChannelEnabled(g_LogChanNetwork, static_cast<LoggingSeverity_t>(1))) {
            char szAddress[32];
            adrServer.ToString(szAddress, sizeof(szAddress));
            LoggingSystem_Log(g_LogChanNetwork, static_cast<LoggingSeverity_t>(1), "Attempting to connect to server %s, with ip addr: %s\n", steamIDServer.Render(), szAddress);
        }
        SteamNetworkingIPAddr address;
        address.SetIPv4(adrServer.GetIPv4(), adrServer.GetPort());
        m_hConnection = g_pNetworkSystem->GetSteamNetworkingSockets()->ConnectByIPAddress(address, 0, nullptr);
    } else {
        if (LoggingSystem_IsChannelEnabled(g_LogChanNetwork, static_cast<LoggingSeverity_t>(1)))
            LoggingSystem_Log(g_LogChanNetwork, static_cast<LoggingSeverity_t>(1), "Attempting to connect to server %s via SDR\n", steamIDServer.Render());
        SteamNetworkingIdentity identity;
        identity.SetSteamID(steamIDServer);
        m_hConnection = g_pNetworkSystem->GetSteamNetworkingSockets()->ConnectToHostedDedicatedServer(identity, 0, 0, nullptr);
    }
    UpdateConnectionState();
}
