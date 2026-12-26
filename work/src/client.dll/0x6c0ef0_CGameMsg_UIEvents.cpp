// src: RTTI (.?AVCGameMsg_k_EMsgNetBufferRemoved@@ in client.dll:0x6c0ef0)
// Reconstructed CGameMsg_k_EMsgNetBufferRemoved::HandleMessage.

#include "../../include/source2/client_game_msg_ui_dispatch.h"

void CGameMsg_k_EMsgNetBufferRemoved::HandleMessage(const CMsgNetBufferRemoved* pMsg) {
    DACGameMsgRegistry_OnNetBufferRemoved(GetDACGameMessageRegistry(), pMsg);
}
