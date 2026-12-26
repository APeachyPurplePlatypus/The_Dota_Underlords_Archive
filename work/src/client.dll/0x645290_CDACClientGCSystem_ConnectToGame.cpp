// src: str "CDACClientGCSystem::ConnectToGame(%s,%s)\n"; assert text and file name in the site record client.dll:0xe2eee8
#include "include/w208_netadr.h"
#include "source2/client_dac_gcsystem.h"
#include "source2/client_dac_network_client.h"
#include "source2/interfaces/ivengineclient2.h"
#include "source2/steamclientpublic.h"
#include "source2/tier0/dbg.h"
#include "source2/tier1/fmtstr.h"

const uint32_t k_HSteamNetConnection_Invalid = 0; // src: public steamnetworkingtypes.h

// client.dll:0x645290
bool CDACClientGCSystem::ConnectToGame(CSteamID steamIDServer, const netadr_s& adrServer) {
    if (GDACNetwork_Client().GetServerConnection() != k_HSteamNetConnection_Invalid) {
        Msg("CDACClientGCSystem::ConnectToGame - already connected\n");
        return false;
    }

    if (adrServer.IsValid()) {
        char szAddress[32];
        adrServer.ToString(szAddress, sizeof(szAddress));
        Msg("CDACClientGCSystem::ConnectToGame(%s,%s)\n", steamIDServer.Render(), szAddress);
    } else {
        Msg("CDACClientGCSystem::ConnectToGame(%s)\n", steamIDServer.Render());
    }

    GDACNetwork_Client().m_bUnkE1 = false;
    GDACNetwork_Client().ConnectToServer(steamIDServer, adrServer);
    if (GDACNetwork_Client().GetServerConnection() == k_HSteamNetConnection_Invalid) {
        AssertMsgAt(GDACNetwork_Client().GetServerConnection() != k_HSteamNetConnection_Invalid,
                    "ClientCore()->ConnectToServer failed to create a connection?",
                    "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\dac\\dac_client_gc_system.cpp", 788);
        return false;
    }
    g_pEngineClient->ClientCmd(CFmtStr("changelevel <empty> dac_dashboard=0 no_steam_server=1 remotedac=%u",
                                       GDACNetwork_Client().GetServerConnection()));
    return true;
}
