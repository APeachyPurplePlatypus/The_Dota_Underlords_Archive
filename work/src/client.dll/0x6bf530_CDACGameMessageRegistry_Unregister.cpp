// src: server.dll:0x2ac7d0 (the same function for the server's handlers); called by every handler destructor with its type and itself.
#include "source2/client_game_message_handlers.h"

// The public SDK's CUtlMap::Remove( key ), which tier1/utlmap.h does not have yet.
static inline bool RemoveKey(CDACGameMessageRegistry::HandlerMap_t& mapHandlers, const int& nType) {
    int iHandler = mapHandlers.FindKey(nType);
    if (iHandler == mapHandlers.InvalidIndex())
        return false;
    mapHandlers.RemoveAt(iHandler);
    return true;
}

// client.dll:0x6bf530
void CDACGameMessageRegistry::UnregisterMessageHandler(int32_t nType, void* pHandler) {
    int iHandler = m_mapHandlers.FindKey(nType);
    if (iHandler == m_mapHandlers.InvalidIndex() || m_mapHandlers[iHandler] != pHandler)
        return;

    RemoveKey(m_mapHandlers, nType);
}
