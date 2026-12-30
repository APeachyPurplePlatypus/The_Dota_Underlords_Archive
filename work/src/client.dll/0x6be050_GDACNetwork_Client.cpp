// src: str "GDACNetwork_Client().GetServerConnection() != k_HSteamNetConnection_Invalid" (client.dll:0x645290)
#include "source2/client_dac_network_client.h"

// client.dll:0x6be050
CDACNetwork_Client& GDACNetwork_Client() {
    static CDACNetwork_Client networkClient;
    return networkClient;
}
