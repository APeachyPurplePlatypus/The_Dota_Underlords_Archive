#pragma once
// CAsyncDataCache<KEY, VALUE>: keeps the answers of the game coordinator (or of a web request) by key and asks again when they
// are too old. src: RTTI .?AV?$CAsyncDataCache@UEventDataCacheKey_t@@VCMsgGCToClientEventInfo@@@@ (vtable client.dll:0xd1b108) and
//      .?AV?$CAsyncDataCache@HVCMsgPuzzleLeaderboardHistogramList@@@@ (0xd49350); str "CAsyncDataCache::RequestCurrentData";
//      libclient.dylib: RequestCurrentData(const KEY&) with one job lambda, DataContainer_t.
// guess: every other member name. The map, its node and its comparator are in the tree name CUtlRBTree<struct CUtlMap<...>::Node_t,...>.
#include <stddef.h>
#include <stdint.h>
#include <memory>

#include "gcsdk_job_lambda.h"
#include "tier1/utlmap.h"

extern uint32_t g_nRTimeCurrent; // src: client.dll:0x111b7e0, the RTime32 of the frame (gcsdk_rr2_helpers_p22.h)

template <class KEY, class VALUE>
class CAsyncDataCache {
public:
    struct DataContainer_t {
        VALUE* m_pData = nullptr;          // +0x00 null until the first answer
        uint32_t m_nTimeReceived = 0;  // +0x08
        uint32_t m_nTimeRequested = 0; // +0x0c the end of the last request
        int m_nFailures = 0;          // +0x10 requests in a row without an answer
        bool m_bRequestPending = false;    // +0x14

        // guess: names. Both users drop the old answer first and store the time before the new one.
        void Clear() {
            if (m_pData) {
                delete m_pData;
                m_pData = nullptr;
            }
        }
        void SetData(VALUE* pData) {
            m_nTimeReceived = g_nRTimeCurrent;
            m_pData = pData;
        }
    };

    // A CUtlMap with the public SDK method that utlmap.h does not have yet; client.dll:0x123c20 has no test for an equal key.
    class CContainerMap : public CUtlMap<KEY, DataContainer_t*, int, CDefLess<KEY> > {
    public:
        int InsertWithDupes(const KEY& key, DataContainer_t* const& insert) {
            typename CUtlMap<KEY, DataContainer_t*, int, CDefLess<KEY> >::Node_t node;
            node.key = key;
            node.elem = insert;
            return this->m_Tree.InsertAllowDuplicates(node);
        }
    };

    virtual bool BYieldingRequestData(const KEY& key, VALUE* pData) = 0;       // slot 0
    virtual bool BIsDataCurrent(const KEY& key, uint32_t nTimeReceived) = 0;    // slot 1
    // Ten seconds more after each failure, at most five minutes.
    virtual bool BCanRetry(uint32_t nTimeRequested, int nFailures) {            // slot 2, client.dll:0x11f430
        int nDelay = nFailures * 10;
        if (nDelay > 300)
            nDelay = 300;
        return g_nRTimeCurrent >= nTimeRequested + nDelay;
    }
    // slot 3, client.dll:0x11f3c0 and 0x1fe440. The recorded names of slots 0 and 3 are Lookup and LookupMany.
    virtual void BYieldingRequestMany(int nKeys, const KEY* pKeys, VALUE** ppData, bool* pResults);
    virtual void OnDataChanged(const KEY& key) = 0;                            // slot 4
    virtual ~CAsyncDataCache(); // slot 5, client.dll:0x11f2b0 and 0x1fe330 (0x11f2b0_EventCacheMap_dtor.cpp)

    DataContainer_t* FindContainer(const KEY& key) {
        int i = m_mapData.FindKey(key);
        return i != m_mapData.InvalidIndex() ? m_mapData[i] : nullptr;
    }

    VALUE* RequestCurrentData(const KEY& key);
    void SetData(const KEY& key, const VALUE& data);

    CContainerMap m_mapData;        // +0x08
    std::shared_ptr<bool> m_pAlive; // +0x38 the destructor clears the flag, a job that ends later leaves the cache alone
};

// client.dll:0x11ecd0
template <class KEY, class VALUE>
void CAsyncDataCache<KEY, VALUE>::SetData(const KEY& key, const VALUE& data) {
    DataContainer_t* pContainer = FindContainer(key);
    if (!pContainer) {
        pContainer = new DataContainer_t();
        m_mapData.InsertWithDupes(key, pContainer);
    }
    pContainer->Clear();
    pContainer->SetData(new VALUE(data));
    OnDataChanged(key);
}

// client.dll:0x11ee30 and 0x1fe6a0. The lambda is client.dll:0x11f0d0 and 0x1fe910, its job 0x124990 and 0x1ff920.
template <class KEY, class VALUE>
VALUE* CAsyncDataCache<KEY, VALUE>::RequestCurrentData(const KEY& key) {
    DataContainer_t* pContainer = FindContainer(key);
    if (!pContainer) {
        pContainer = new DataContainer_t();
        m_mapData.InsertWithDupes(key, pContainer);
    } else {
        if (pContainer->m_bRequestPending)
            return pContainer->m_pData;
        if (pContainer->m_pData && BIsDataCurrent(key, pContainer->m_nTimeReceived))
            return pContainer->m_pData;
        if (pContainer->m_nTimeRequested > pContainer->m_nTimeReceived && !BCanRetry(pContainer->m_nTimeRequested, pContainer->m_nFailures))
            return pContainer->m_pData;
    }
    pContainer->m_bRequestPending = true;

    std::shared_ptr<bool> pAlive = m_pAlive;
    auto request = [this, key, pAlive] {
        if (!*pAlive)
            return;
        std::unique_ptr<VALUE> pData(new VALUE);
        bool bReceived = BYieldingRequestData(key, pData.get());
        if (!*pAlive)
            return;

        DataContainer_t* pContainer = FindContainer(key);
        if (!pContainer) {
            pContainer = new DataContainer_t();
            pContainer->m_bRequestPending = true;
            m_mapData.InsertWithDupes(key, pContainer);
        }
        if (bReceived) {
            pContainer->Clear();
            pContainer->SetData(pData.release());
            pContainer->m_nFailures = 0;
        } else {
            ++pContainer->m_nFailures;
        }
        pContainer->m_nTimeRequested = g_nRTimeCurrent;
        pContainer->m_bRequestPending = false;
        OnDataChanged(key);
    };
    GCSDK::StartJob(new GCSDK::GCClientJobLambda<decltype(request)>(GCSDK::GetGCClient(), "CAsyncDataCache::RequestCurrentData", request),
                    nullptr);
    return pContainer->m_pData;
}
