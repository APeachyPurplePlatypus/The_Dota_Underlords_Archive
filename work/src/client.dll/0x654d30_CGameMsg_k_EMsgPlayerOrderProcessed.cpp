#include "dac_gamemessages.pb.h"
#include "source2/client_player_order_processed.h"

// src: guess - client.dll:0x654d30 completes the callback registered for this command ID.
void CGameMsg_k_EMsgPlayerOrderProcessed::HandleMessage(const CMsgPlayerOrderProcessed* pMsg) {
    const int index = g_mapPlayerOrderCallbacks.Find(pMsg->command_id());
    if (index == g_mapPlayerOrderCallbacks.InvalidIndex())
        return;

    g_mapPlayerOrderCallbacks[index]->OnOrderProcessed();
    delete g_mapPlayerOrderCallbacks[index];
    g_mapPlayerOrderCallbacks.RemoveAt(index);
}
