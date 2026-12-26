// src: called by every ~CServerMessageHandler (server.dll:0x1c93d0 and its siblings) with the message id and the handler;
//      the object is the function-local static of server.dll:0x2a88d0. guess: names (as in those sources).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlmap.h"

typedef CUtlMap<int, void*, int, CDefLess<int>> MessageHandlerMap_t;

// The public SDK's CUtlMap::Remove( key ), which tier1/utlmap.h does not have yet.
static inline bool RemoveKey(MessageHandlerMap_t& mapHandlers, const int& nMsgId) {
    int iHandler = mapHandlers.FindKey(nMsgId);
    if (iHandler == mapHandlers.InvalidIndex())
        return false;
    mapHandlers.RemoveAt(iHandler);
    return true;
}

class CGameMsgMgr {
public:
    void Unregister(int nMsgId, void* pHandler);

    uint8_t m_Opaque00[0xd0];                             // RULE-EXCEPTION: filler-member, tables of the manager not used here
    MessageHandlerMap_t m_mapHandlers; // +0xd0
};
static_assert(offsetof(CGameMsgMgr, m_mapHandlers) == 0xd0, "CGameMsgMgr::m_mapHandlers");

// server.dll:0x2ac7d0
void CGameMsgMgr::Unregister(int nMsgId, void* pHandler) {
    int iHandler = m_mapHandlers.FindKey(nMsgId);
    if (iHandler == m_mapHandlers.InvalidIndex() || m_mapHandlers[iHandler] != pHandler)
        return;

    RemoveKey(m_mapHandlers, nMsgId);
}
