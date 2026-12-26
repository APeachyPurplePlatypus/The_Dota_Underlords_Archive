// game/client/c_servervoice.cpp: C_ServerVoiceHandler::GetVoiceTransmitMode, client.dll:0x807540 (137 B)
// src: RTTI .?AVC_ServerVoiceHandler@@ (vtable client.dll:0xe79130 slot 0); the return values are the shipped constants
#include "source2/client_peer2peer.h"
#include "source2/client_server_voice.h"
#include "source2/network_client_service.h"

int C_ServerVoiceHandler::GetVoiceTransmitMode() {
    if (!g_pNetworkClientService->IsConnected())
        return 0;
    switch (g_ServerPeerGroup.GetVoiceRecordMode()) {
    case VOICE_RECORD_NONE:
        return 0;
    case VOICE_RECORD_OPEN_MIC:
        return mic_listen_while_nonfocused.GetInt() ? 2 : 3;
    case VOICE_RECORD_PUSH_TO_TALK:
        return 4;
    default:
        return 0;
    }
}
