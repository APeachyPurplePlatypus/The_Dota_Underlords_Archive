// src: guess - CEntityUpdateContext constructor (server.dll:0xb1c540 / client.dll:0xa4ab40, 586 B x2);
//      allocated with size 0xe8 in CEntitySystem (server.dll:0xb28499 / client.dll:0xa55f79),
//      queries INetworkMessages::GetFieldChangeCallbackOrderCount & GetFieldChangeCallbackPriorities.

#include "source2/entity_common.h"
#include "source2/interfaces/inetworkmessages.h"

CEntityUpdateContext::CEntityUpdateContext(INetworkFieldScratchData* pScratchData, IFieldChangeLimitSpew* pLimitSpew)
    : m_pScratchData(pScratchData)
    , m_pLimitSpew(pLimitSpew)
    , m_nCurrentOrder(-1)
    , m_bActive(false)
    , m_bDeferred(false)
    , m_bDirty(false)
    , m_pFieldD8(nullptr)
    , m_pFieldE0(nullptr) {
    int nCount = g_pNetworkMessages->GetFieldChangeCallbackOrderCount();
    m_vecOrderLists.SetCountNonDestructively(nCount);
    m_vecPriorities.SetCountNonDestructively(nCount);
    g_pNetworkMessages->GetFieldChangeCallbackPriorities(nCount, m_vecPriorities.Base());
}
