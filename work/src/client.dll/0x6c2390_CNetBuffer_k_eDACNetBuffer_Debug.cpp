// src: RTTI (.?AV?$CGameNetBufferHandler@$03VCDACNetBuffer_Debug@@@@ in client.dll:0x6c2390)
// Reconstructed CGameNetBufferHandler<4, CDACNetBuffer_Debug>::~CGameNetBufferHandler.

#include "../../include/source2/client_net_buffer_debug.h"

template <int kBufferType, typename TMsg>
CGameNetBufferHandler<kBufferType, TMsg>::~CGameNetBufferHandler() {
    GetDACNetBufferRegistry()->UnregisterBuffer(kBufferType, this);
}

template class CGameNetBufferHandler<4, CDACNetBuffer_Debug>;
