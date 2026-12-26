#include "source2/entity_common.h"

struct AsyncCaption_t;
class CAsyncCaptionResource;

// src: guess - client.dll 0x8b75d0 frees the data and recycles the slot index.
// The high word of a block handle is checked against the serial at 0x8b2343.
struct CaptionResourceCache
{
    struct Entry
    {
        unsigned int m_nLastUse;
        int m_nSize;
        CAsyncCaptionResource* m_pResource;
        unsigned short m_nSerial;
        unsigned short m_nLockCount;
    };

    bool FreeResource(int index);
    void Flush();

    CUtlVector<int> m_FreeIndices;
    CUtlVector<Entry> m_Resources;
    int m_nMemoryLimit;
    int m_nMemoryUsed;
    unsigned int m_nUseCounter; // 0x8b1b50 copies this into Entry::m_nLastUse
};
static_assert(sizeof(CaptionResourceCache::Entry) == 0x18, "caption cache entry stride");

inline void CaptionResourceCache::Flush()
{
    for (int i = 0; i < m_Resources.Count(); ++i)
    {
        if (!m_Resources[i].m_nLockCount)
            FreeResource(i);
    }
}

// src: RTTI - client.dll 0xea19e0, CAutoGameSystem base
class CAsyncCaptionResourceManager : public CAutoGameSystem
{
public:
    void Shutdown() override;

private:
    void ClearRequestedBlocks(); // src: guess - 0x8b2280 clears each file's requested block tree

    uint64_t m_unk10; // Zero in the static instance at 0x10c7f00, purpose unknown.
    CaptionResourceCache m_Cache;
    CUtlVector<AsyncCaption_t>* m_pCaptionFiles; // +0x58, walked by ClearRequestedBlocks
};

// src: IGameSystem slot 2, client.dll 0x8b19b0
void CAsyncCaptionResourceManager::Shutdown()
{
    ClearRequestedBlocks();
    m_Cache.Flush();
}
