// src: server.dll:0x2ac7d0 (the same function for the server's handlers); called by every handler destructor with its type and itself.
#include "source2/client_net_buffer_debug.h"

// The public SDK's CUtlMap::Remove( key ), which tier1/utlmap.h does not have yet.
static inline bool RemoveKey(CNetBufferDebugRegistry::HandlerMap_t& mapHandlers, const int& nType) {
    int iHandler = mapHandlers.FindKey(nType);
    if (iHandler == mapHandlers.InvalidIndex())
        return false;
    mapHandlers.RemoveAt(iHandler);
    return true;
}

// client.dll:0x6bf8b0
void CNetBufferDebugRegistry::UnregisterBuffer(int32_t nType, void* pHandler) {
    int iHandler = m_mapHandlers.FindKey(nType);
    if (iHandler == m_mapHandlers.InvalidIndex() || m_mapHandlers[iHandler] != pHandler)
        return;

    RemoveKey(m_mapHandlers, nType);
}
