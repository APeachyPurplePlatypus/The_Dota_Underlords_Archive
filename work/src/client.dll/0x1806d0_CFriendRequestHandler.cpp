// src: RTTI (.?AVCFriendRequestHandler@@ in client.dll:0x1806d0)
// Reconstructed CFriendRequestHandler::~CFriendRequestHandler.

#include "../../include/source2/client_friend_request_handler.h"

CFriendRequestHandler::~CFriendRequestHandler() {
    for (int32_t i = 0; i < g_FriendGCListeners.m_Size; ++i) {
        if (g_FriendGCListeners.m_pMemory[i].m_pHandler == this) {
            int32_t nMove = g_FriendGCListeners.m_Size - i - 1;
            if (nMove > 0) {
                memmove(
                    &g_FriendGCListeners.m_pMemory[i],
                    &g_FriendGCListeners.m_pMemory[i + 1],
                    static_cast<size_t>(nMove) * sizeof(CFriendListenerEntry));
            }
            --g_FriendGCListeners.m_Size;
            break;
        }
    }
    m_Sub18.Reset();
}
