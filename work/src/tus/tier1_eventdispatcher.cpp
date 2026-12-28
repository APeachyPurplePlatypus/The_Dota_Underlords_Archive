// tier1 event dispatcher: the listener list changes shared by all dispatcher templates.
// src: server.dll:0xbf8160..0xbf86dd, client.dll:0xc12220..; file name from the header's assert path.

#include "../../include/source2/tier1/eventdispatcher.h"

// Listeners stay sorted by falling priority; a new one goes behind those of the same priority.
void CEventDispatcher_Base::AddListener(const CUtlAbstractDelegate& delegate, int nDelegateParamCount, bool bDelegateReturnsVoid,
                                        ListenerList_t& listeners, int nPriority, const char* pszName) {
    int nStart = 0;
    int nEnd = listeners.Count() - 1;
    while (nStart <= nEnd) {
        int nMid = (nStart + nEnd) >> 1;
        if (listeners[nMid].m_nPriority >= nPriority) {
            nStart = nMid + 1;
        } else {
            nEnd = nMid - 1;
        }
    }

    int nIndex = listeners.InsertBefore(nStart);
    listeners[nIndex].m_nPriority = nPriority;
    listeners[nIndex].m_Delegate.SetMementoFrom(delegate);
    listeners[nIndex].m_nDelegateParamCount = (uint8_t)nDelegateParamCount;
    listeners[nIndex].m_bDelegateReturnsVoid = bDelegateReturnsVoid;
    listeners[nIndex].m_pszName = pszName;

    for (DelegateIterator_Base_t* pIterator = m_pActiveIterators; pIterator; pIterator = pIterator->pNext) {
        if (pIterator->pListeners != &listeners) {
            continue;
        }
        if (nIndex <= pIterator->nCurrent) {
            ++pIterator->nCurrent;
        }
        int i = pIterator->skipListeners.Count() - 1;
        for (; i >= 0; --i) {
            int& nPending = pIterator->skipListeners[i];
            if (nPending < nIndex) {
                break;
            }
            ++nPending;
        }
        if (i >= 0) {
            pIterator->skipListeners.InsertAfter(i, nIndex);
        } else {
            pIterator->skipListeners.AddToHead(nIndex);
        }
    }
}

bool CEventDispatcher_Base::RemoveListener(const CUtlAbstractDelegate& delegate, ListenerList_t& listeners) {
    int nCount = listeners.Count();
    for (int nIndex = 0; nIndex < nCount; ++nIndex) {
        if (!listeners[nIndex].m_Delegate.IsEqual(delegate)) {
            continue;
        }

        listeners.Remove(nIndex);
        for (DelegateIterator_Base_t* pIterator = m_pActiveIterators; pIterator; pIterator = pIterator->pNext) {
            if (pIterator->pListeners != &listeners) {
                continue;
            }
            if (nIndex <= pIterator->nCurrent) {
                --pIterator->nCurrent;
            }
            for (int i = pIterator->skipListeners.Count() - 1; i >= 0; --i) {
                int& nPending = pIterator->skipListeners[i];
                if (nPending < nIndex) {
                    break;
                }
                if (nPending == nIndex) {
                    pIterator->skipListeners.Remove(i);
                } else {
                    --nPending;
                }
            }
        }
        return true;
    }
    return false;
}

// Advances a dispatch iterator past any skipped listener indices and updates its telemetry-scope flag.
// guess: name. src: client.dll:0xc12340 (190 B, exact-refs).
CEventDispatcher_Base::EventListenerInfo_t* CEventDispatcher_Base::NextListener(DelegateIterator_Base_t* pIterator) {
    if (!pIterator->pListeners->IsValidIndex(pIterator->nCurrent)) {
        pIterator->bIsInListenerTelemetryScope = false;
        return nullptr;
    }

    EventListenerInfo_t& info = (*pIterator->pListeners)[pIterator->nCurrent];
    do {
        if (pIterator->bIteratingForward) {
            ++pIterator->nCurrent;
        } else {
            --pIterator->nCurrent;
        }
    } while (pIterator->skipListeners.IsValidIndex(pIterator->skipListeners.Find(pIterator->nCurrent)));

    if (info.m_pszName) {
        pIterator->bIsInListenerTelemetryScope = true;
    } else {
        pIterator->bIsInListenerTelemetryScope = false;
    }
    return &info;
}
