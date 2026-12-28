#pragma once

#include "client_game_message_handlers.h"

class CMsgPlayerOrderProcessed;

// src: guess - client.dll:0x654d30 invokes slot 1 before deleting through slot 0.
class IPlayerOrderCallback {
public:
    virtual ~IPlayerOrderCallback() = default;
    virtual void OnOrderProcessed() = 0;
};

extern CUtlMap<uint32_t, IPlayerOrderCallback*, int, CDefLess<uint32_t>> g_mapPlayerOrderCallbacks;

// src: RTTI CGameMsg_k_EMsgPlayerOrderProcessed, dac_gamemessages.proto (message 16)
class CGameMsg_k_EMsgPlayerOrderProcessed : public CGameMessageHandler<16, CMsgPlayerOrderProcessed> {
public:
    void HandleMessage(const CMsgPlayerOrderProcessed* pMsg);
};
