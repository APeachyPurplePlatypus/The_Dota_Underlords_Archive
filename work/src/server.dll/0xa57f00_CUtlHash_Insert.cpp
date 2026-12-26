// src: public/tier1/utlhash.h (CUtlHash<Data, CompareFunctor, KeyFunctor>::Insert);
//      disasm (server.dll:0xa57f00..0xa58055, 341 B, 3 CHAININFO chunks;
//      16-byte key/value entry hashed via MurmurHash2(&entry.m_nKey, 8, 0x3501a674)).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/generichash.h"
#include "source2/tier1/utlhash.h"

// src: guess - 16-byte hash entry keyed by 64-bit integer
struct HashEntry16_t {
    uint64_t m_nKey;
    uint64_t m_nValue;
};
static_assert(sizeof(HashEntry16_t) == 16, "HashEntry16_t size");

struct HashEntry16Compare {
    bool operator()(const HashEntry16_t& a, const HashEntry16_t& b) const {
        return a.m_nKey == b.m_nKey;
    }
};

struct HashEntry16Key {
    unsigned int operator()(const HashEntry16_t& entry) const {
        return MurmurHash2(&entry.m_nKey, 8, 0x3501a674u);
    }
};

class CHashEntry16Table : public CUtlHash<HashEntry16_t, HashEntry16Compare, HashEntry16Key> {
public:
    UtlHashHandle_t Insert(const HashEntry16_t& src); // src: server.dll:0xa57f00
};

UtlHashHandle_t CHashEntry16Table::Insert(const HashEntry16_t& src) {
    unsigned int nKey = m_KeyFunc(src);
    unsigned int ndxBucket;
    if (m_bPowerOfTwo) {
        ndxBucket = nKey & m_ModMask;
    } else {
        ndxBucket = nKey % static_cast<unsigned int>(m_Buckets.Count());
    }

    HashBucketList_t& bucket = m_Buckets[ndxBucket];
    int nCount = bucket.Count();
    int i = 0;
    for (; i < nCount; ++i) {
        if (m_CompareFunc(bucket[i], src)) {
            break;
        }
    }
    if (i == nCount) {
        int nIndex = bucket.AddToTail(src);
        return BuildHandle(static_cast<int>(ndxBucket), nIndex);
    }
    return BuildHandle(static_cast<int>(ndxBucket), i);
}
