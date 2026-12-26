// src: guess - AddRef CEntityKeyValues entry and append 24-byte record to CUtlVector (server.dll:0x742a50, client.dll:0x701c20)
#include <cstdint>
#include "source2/entity_common.h"
#include "source2/tier1/utlvector.h"

struct KvEntry24_t {
    void* m_pOwner;
    CEntityKeyValues* m_pKv;
    int32_t m_nKey;
};

class CKvEntryListHost {
public:
    uint64_t m_reserved;
    CUtlVector<KvEntry24_t> m_vecEntries;

    void AddEntry(void* pOwner, CEntityKeyValues* pKv, int32_t nKey) {
        KvEntry24_t entry;
        entry.m_pOwner = pOwner;
        entry.m_pKv = pKv;
        ++entry.m_pKv->m_nRefCount;
        if (entry.m_pKv->m_bLogRefCounts && LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_WARNING)) {
            LoggingSystem_Log(LOG_GENERAL, LS_WARNING, "kv 0x%p AddRef refcount == %d\n", entry.m_pKv, entry.m_pKv->m_nRefCount);
        }
        entry.m_nKey = nKey;
        m_vecEntries.AddToTail(entry);
    }
};

void ForceAddEntry(CKvEntryListHost* p, void* pOwner, CEntityKeyValues* pKv, int32_t nKey) {
    p->AddEntry(pOwner, pKv, nKey);
}
