// src: str "dac_local_server_hnetconnection" (ConVar client.dll:0x115ea00, registered at 0x38c30 with the callback 0x6c1f80),
//      "dac_connect" / "Connect to a server." (command registered at client.dll:0x38c80 with the handler 0x6c1fd0),
//      "CDACNetwork_Client::ConnectToServer"
#include "source2/client_command_args.h"
#include "source2/client_dac_network_client.h"
#include "source2/steamclientpublic.h"
#include "source2/tier1/convar.h"
#include "include/w208_netadr.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsgFormat, ...); // src: imp:tier0.dll!Msg

extern ConVar dac_local_server_hnetconnection; // src: client.dll:0x115ea00

const int k_nDefaultServerPort = 27015; // guess: name

inline void CDACNetwork_Client::ConnectToServer() {
    DisconnectFromServer(2003, "CDACNetwork_Client::ConnectToServer");
    if (int32_t hConnection = dac_local_server_hnetconnection.GetInt())
        m_hConnection = hConnection;
    UpdateConnectionState();
}

// client.dll:0x6c1f80
void OnLocalServerNetConnectionChanged(IConVar* var, const char* pOldValue, float flOldValue) { // guess: name
    DACNetworkClient()->ConnectToServer();
}

// client.dll:0x6c1fd0
void ConCmd_dac_connect(const CCommandContext& context, const CCommand& args) {
    if (args.ArgC() < 2) {
        DACNetworkClient()->ConnectToServer();
        return;
    }

    netadr_t adrServer;
    if (!adrServer.SetFromString(args[1], true)) {
        Msg("Unable to resolve host '%s'\n", args[1]);
        return;
    }
    adrServer.SetPort(args.ArgC() > 3 ? V_atoi(args[3]) : k_nDefaultServerPort);
    DACNetworkClient()->ConnectToServer(CSteamID(), adrServer);
}
