// src: guess - game/tier1 container destructors (2-DLL twins with client.dll)

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlvector.h"

class __declspec(dllimport) CThreadMutex {
public:
    ~CThreadMutex();
};

class CUtlStringPoolBlock {
public:
    ~CUtlStringPoolBlock();
};

class CLockFreeQueueDrainOps {
public:
    void DrainOneIfClosing();
};

// src: guess - 8-byte hashtable slot (4-byte flag/hash + 4-byte key) matching server.dll:0xb1ce80
struct CompactHashEntry_t {
    uint32_t m_nFlagsAndHash;
    uint32_t m_nKey;

    bool IsValid() const { return static_cast<int32_t>(m_nFlagsAndHash) >= 0; }
    void MarkInvalid() { m_nFlagsAndHash = 0x80000000u; }
};

class CCompactKeyHashTable {
public:
    CUtlMemory<CompactHashEntry_t, int> m_table;
    int m_nCount;
    int m_nMinSize;
    bool m_bSizeLocked;

    ~CCompactKeyHashTable() {
        int used = m_nCount;
        if (used != 0) {
            CompactHashEntry_t* table = m_table.Base();
            for (int i = m_table.Count() - 1; i >= 0; --i) {
                if (table[i].IsValid()) {
                    table[i].MarkInvalid();
                    if (--used == 0)
                        break;
                }
            }
            m_nCount = 0;
        }
    }
};

// src: guess - server.dll:0xb1ce80 (222 B, 2-DLL twin)
class CTableMutexPoolState {
public:
    CCompactKeyHashTable m_Table;
    uint64_t m_Metadata[2];
    CUtlVector<uint32_t> m_Entries;
    CThreadMutex m_Mutex;
    uint64_t m_PoolPrefix[6];
    CUtlStringPoolBlock m_PoolBlock;

    ~CTableMutexPoolState();
};

CTableMutexPoolState::~CTableMutexPoolState() {
}

// src: guess - server.dll:0xb1d4d0 (383 B, 2-DLL twin)
// Calls base reset helper (server.dll:0xb2c8c0) and tail-calls CLockFreeQueueDrainOps::DrainOneIfClosing (server.dll:0xbed120).
extern "C" void ResetBucketState(void* pState);

class CQueueResetBase : public CLockFreeQueueDrainOps {
public:
    ~CQueueResetBase() {
        ResetBucketState(this);
        DrainOneIfClosing();
    }
};

class CMultiVectorQueueState : public CQueueResetBase {
public:
    uint64_t m_QueueFields[40];
    CUtlVector<uint32_t> m_VecA;
    CUtlVector<uint32_t> m_VecB;
    CUtlVector<uint32_t> m_VecC;

    ~CMultiVectorQueueState();
};

CMultiVectorQueueState::~CMultiVectorQueueState() {
}

static_assert(sizeof(CompactHashEntry_t) == 0x08, "CompactHashEntry_t size");
static_assert(offsetof(CTableMutexPoolState, m_Entries) == 0x30, "m_Entries");
static_assert(offsetof(CTableMutexPoolState, m_Mutex) == 0x48, "m_Mutex");
static_assert(offsetof(CTableMutexPoolState, m_PoolBlock) == 0x80, "m_PoolBlock");
static_assert(offsetof(CMultiVectorQueueState, m_VecA) == 0x140, "m_VecA");
static_assert(offsetof(CMultiVectorQueueState, m_VecB) == 0x158, "m_VecB");
static_assert(offsetof(CMultiVectorQueueState, m_VecC) == 0x170, "m_VecC");
