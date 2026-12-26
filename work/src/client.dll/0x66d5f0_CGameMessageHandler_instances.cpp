// src: RTTI (.?AV?$CGameMessageHandler@... in client.dll:0x100000, 0x66d5f0, 0x6c0e10, 0x6c0e70, 0x6c0f10, 0x6c1060)
// Reconstructed CGameMessageHandler<kMsgType, TMsg> destructors and CGameMsg_k_EMsgNetBufferContents::HandleMessage.

#include "../../include/source2/client_game_message_handlers.h"

template <int kMsgType, typename TMsg>
CGameMessageHandler<kMsgType, TMsg>::~CGameMessageHandler() {
    GetDACGameMessageRegistry()->UnregisterMessageHandler(kMsgType, this);
}

template class CGameMessageHandler<4, CMsgClientConnectionComplete>;
template class CGameMessageHandler<3, CMsgClientConnectionStarted>;
template class CGameMessageHandler<2, CMsgNetBufferContents>;
template class CGameMessageHandler<8, CMsgPlayerCombinedHero>;
template class CGameMessageHandler<9, CMsgPlayerCombatResult>;

void CGameMsg_k_EMsgNetBufferContents::HandleMessage(const CMsgNetBufferContents* pMsg) {
    GetDACGameMessageRegistry()->OnNetBufferContents(pMsg);
}
