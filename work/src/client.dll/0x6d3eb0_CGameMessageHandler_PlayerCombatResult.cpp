#include "source2/shared_engine_helpers_g13.h"
#include "source2/client_game_message_handlers.h"
#include <google/protobuf/descriptor.h>
#include "dac_gamemessages.pb.h"

extern int g_GameMsgChannel; // src: guess - client.dll:0x11539e8

template <int kMsgType, typename TMsg>
void CGameMessageHandler<kMsgType, TMsg>::Dispatch(int, const void* data, int size) {
    TMsg message;
    if (!message.ParseFromArray(data, size)) {
        if (LoggingSystem_IsChannelEnabled(g_GameMsgChannel, LS_ASSERT)) {
            LoggingSystem_Log(g_GameMsgChannel, LS_ASSERT,
                              "Failed to parse message %s from provided network data of %u bytes\n",
                              message.GetDescriptor()->name().c_str(), size);
        }
    } else {
        HandleMessage(&message);
    }
}

// src: RTTI CGameMessageHandler<9, CMsgPlayerCombatResult>, client.dll:0x6d3eb0
template void CGameMessageHandler<9, CMsgPlayerCombatResult>::Dispatch(int, const void*, int);
