#pragma once
// src: RTTI (.?AVCGameMsg_k_EMsgNetBufferRemoved@@ in client.dll:0x6c0ef0)
// Canonical Source 2 DAC game message handler (reads client_game_message_handlers.h read-only;
// forward-declares protobuf message type only, 0 shadow structs).

#include <stddef.h>
#include <stdint.h>

#include "client_game_message_handlers.h"

class CMsgNetBufferRemoved;

extern void DACGameMsgRegistry_OnNetBufferRemoved(CDACGameMessageRegistry* pReg, const CMsgNetBufferRemoved* pMsg); // src: client.dll:0x6bf9a0

class CGameMsg_k_EMsgNetBufferRemoved : public CGameMessageHandler<3, CMsgNetBufferRemoved> {
public:
    void HandleMessage(const CMsgNetBufferRemoved* pMsg); // src: client.dll:0x6c0ef0
};
