// src: RTTI (.?AV?$CAsyncDataCache@UEventDataCacheKey_t@@VCMsgGCToClientEventInfo@@@@ at client.dll:0x11f2b0,
//            .?AV?$CAsyncDataCache@HVCMsgPuzzleLeaderboardHistogramList@@@@ at client.dll:0x1fe330)
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

#define SOURCE2_UTLRBTREE_LEGACY_TRIVIAL
#include "source2/tier1/utlrbtree.h"

struct EventDataCacheKey_t {
    uint64_t m_nKey;
};

class CMsgGCToClientEventInfo {
public:
    virtual ~CMsgGCToClientEventInfo() {}
};

class CMsgPuzzleLeaderboardHistogramList {
public:
    virtual ~CMsgPuzzleLeaderboardHistogramList() {}
};

struct SharedRefCountBase {
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    // volatile: std::_Ref_count_base::_Uses/_Weaks (lock xadd)
    volatile long m_Uses;
    // volatile: std::_Ref_count_base::_Uses/_Weaks (lock xadd)
    volatile long m_Weaks;
};

struct SharedBoolHandle {
    bool* m_pFlag;
    SharedRefCountBase* m_pRep;

    ~SharedBoolHandle() {
        SharedRefCountBase* pRep = m_pRep;
        if (pRep != nullptr) {
            if (_InterlockedExchangeAdd(&pRep->m_Uses, -1) == 1) {
                pRep->Destroy();
                if (_InterlockedExchangeAdd(&pRep->m_Weaks, -1) == 1) {
                    pRep->DeleteThis();
                }
            }
        }
    }
};

template <typename K, typename V>
struct AsyncDataCacheEntry_t {
    uint64_t m_Key;
    V** m_ppValue;
};

template <> void CUtlRBTree<AsyncDataCacheEntry_t<EventDataCacheKey_t, CMsgGCToClientEventInfo>, int>::RemoveAll();
template <> void CUtlRBTree<AsyncDataCacheEntry_t<int, CMsgPuzzleLeaderboardHistogramList>, int>::RemoveAll();

template <typename K, typename V>
struct CAsyncDataCacheTree : public CUtlRBTree<AsyncDataCacheEntry_t<K, V>, int> {
    void ClearPending(); // src: client.dll:0x123d80
    ~CAsyncDataCacheTree() { this->RemoveAll(); }
};

template <typename K, typename V>
class CAsyncDataCache {
public:
    virtual ~CAsyncDataCache();

    CAsyncDataCacheTree<K, V> m_Entries; // +0x08..+0x38
    SharedBoolHandle m_Alive;            // +0x38..+0x48
};

template <typename K, typename V>
CAsyncDataCache<K, V>::~CAsyncDataCache() {
    *m_Alive.m_pFlag = false;
    for (int i = 0; i < m_Entries.MaxElement(); ++i) {
        if (m_Entries.IsValidIndex(i)) {
            V** ppVal = m_Entries.Element(i).m_ppValue;
            if (*ppVal != nullptr) {
                delete *ppVal;
            }
            *m_Entries.Element(i).m_ppValue = nullptr;
        }
    }
    m_Entries.ClearPending();
}

template class CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>;
template class CAsyncDataCache<int, CMsgPuzzleLeaderboardHistogramList>;
