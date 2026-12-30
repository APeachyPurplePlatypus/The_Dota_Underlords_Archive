// src: str fieldpathpacker.cpp at server.dll:0xc7cdc0.
// src: guess - CFieldPathPacker::FindOrAdd returns a tagged stable index for a field path.
// The table lookup at server.dll:0xbfe830 uses 8-byte buckets and 32-byte list nodes.

#include "source2/predictioncopy.h"
#include "source2/tier0_rwlock_fastread.h"
#include "source2/tier1/utllinkedlist.h"
#include <stddef.h>
#include <stdint.h>

struct CFieldPathHashEntry {
    int32_t m_nFlagsAndHash; // +0x00
    uint32_t m_nDataIndex;   // +0x04
};

class CFieldPathStableHashtable {
public:
    CUtlMemory<CFieldPathHashEntry> m_Buckets;
    int m_nUsed;                    // +0x10
    int m_nMinSize;                 // +0x14
    bool m_bSizeLocked;             // +0x18
    CUtlLinkedList<CFieldPath, uint32_t> m_Paths; // +0x20

    unsigned int DoLookup(const CFieldPath& path, unsigned int hash, unsigned int* pPreviousInChain) const;
    uint32_t Insert(const CFieldPath& path); // src: server.dll:0xbfe530
};

static_assert(offsetof(CFieldPathStableHashtable, m_Paths) == 0x20, "CFieldPathStableHashtable::m_Paths");

static const char kFieldPathPackerFile[] =
    "C:\\buildworker\\dac_rel_win64\\build\\src\\tier2\\fieldpathpacker.cpp";

class CFieldPathPacker {
public:
    static constexpr uint32_t kPackedPathFlag = 0x80000000u;
    uint32_t FindOrAdd(const CFieldPath& path);

    CThreadRWLock_FastRead m_Lock;      // +0x00..+0x3f
    CFieldPathStableHashtable m_Table;  // +0x40
};
static_assert(offsetof(CFieldPathPacker, m_Table) == 0x40, "CFieldPathPacker::m_Table");

static inline unsigned int HashFieldPath(const CFieldPath& path) {
    // src: server.dll:0xc7cd88 and 0xc7cda0. CFieldPath::Path_SetCount caps depth at six.
    constexpr int kMaxFieldPathDepth = 6;
    static const int s_aOffsets[kMaxFieldPathDepth] = { 512, 2048, 2048, 0, 0, 0 };
    static const int s_aShifts[kMaxFieldPathDepth] = { 0, 8, 16, 24, 24, 24 };
    unsigned int nHash = 0;
    const int nCount = path.m_nCount;
    if (nCount <= 0)
        return 0;
    for (unsigned i = 0; i < static_cast<unsigned>(nCount); ++i) {
        const uint16_t* elements = path.m_InlineElements;
        if (path.m_bReadOnly)
            elements = path.m_pElements;
        int delta = static_cast<int16_t>(elements[i]) - s_aOffsets[i];
        nHash += static_cast<unsigned int>(delta) << s_aShifts[i];
    }
    return nHash;
}

static uint32_t FindPath(const CFieldPathStableHashtable& table, const CFieldPath& path) {
    constexpr int kMissingBucket = -1;
    const int bucket = static_cast<int>(table.DoLookup(path, HashFieldPath(path), nullptr));
    return bucket == kMissingBucket ? UINT32_MAX : table.m_Buckets[bucket].m_nDataIndex;
}

uint32_t CFieldPathPacker::FindOrAdd(const CFieldPath& path) {
    constexpr int kReadLockLine = 131;
    constexpr int kWriteUpgradeLine = 136;
    constexpr int kWriteUnlockLine = 140;
    constexpr int kReadUnlockLine = 144;

    m_Lock.LockForRead(kFieldPathPackerFile, kReadLockLine);

    uint32_t nIndex = FindPath(m_Table, path);

    if (nIndex == UINT32_MAX) {
        m_Lock.UnlockRead_LockForWrite(kFieldPathPackerFile, kWriteUpgradeLine);
        // Insert rechecks the path in case another writer added it during the upgrade.
        nIndex = m_Table.Insert(path);
        m_Lock.UnlockWrite(kFieldPathPackerFile, kWriteUnlockLine);
    } else {
        m_Lock.UnlockRead(kFieldPathPackerFile, kReadUnlockLine);
    }

    return nIndex | kPackedPathFlag;
}
