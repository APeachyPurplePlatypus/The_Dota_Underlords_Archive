// src: RTTI (??_7CGameEventManager@@6B@, server.dll:0xef28b0);
//      work/include/source2/gameeventmanager.h (CGameEventManager layout, g_pGameEventManager at server.dll:0x12b3870);
//      work/include/source2/tier1/utlsymbollarge.h (CUtlSymbolTableLarge, CUtlSymbolLargeHashtable);
//      work/include/source2/tier1/memblockallocator.h (CUtlMemoryBlockAllocator ctor server.dll:0xbecd50).
#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlvector.h"

struct CGameEventCallback;
class IGameEvent;
class IGameEventListener2;
class CGameEventManager;
class KeyValues;

// src: work/include/source2/gameeventmanager.h (CGameEventDescriptor, sizeof 0x48)
class CGameEventDescriptor {
public:
    void* m_pOwner;                                // +0x00
    int m_nEventID;                                // +0x08
    int m_nMapIndex;                               // +0x0c
    KeyValues* m_pKeys;                            // +0x10
    CUtlVector<CGameEventCallback*> m_Listeners;   // +0x18
    bool m_bLocal;                                 // +0x30
    bool m_bReliable;                              // +0x31
    const char* m_pszSourceFile;                   // +0x38
    void* m_pExtraData;                            // +0x40
};
static_assert(sizeof(CGameEventDescriptor) == 0x48, "CGameEventDescriptor size");

typedef int UtlSymLargeId_t;
typedef uint32_t MemBlockHandle_t;

bool StringLessThan(const char* const& lhs, const char* const& rhs); // src: server.dll:0x209ba0

// src: public/tier1/memblockallocator.h; server.dll:0xbecd50
class CEventSymbolBlockAllocator {
public:
    CEventSymbolBlockAllocator(int nGrowSize, int nPageSize); // src: server.dll:0xbecd50
    ~CEventSymbolBlockAllocator();                            // src: server.dll:0xbed040

private:
    struct MemPage_t {
        uint32_t m_nTotalSize; // +0x00
        uint32_t m_nUsedSize;  // +0x04
        uint8_t* m_pMemory;    // +0x08
    };

    uint32_t m_nMaxPagesExp;          // +0x00
    uint32_t m_nPageIndexMask;        // +0x04
    uint32_t m_nPageIndexShift;       // +0x08
    uint32_t m_nBlockOffsetMask;      // +0x0c
    CUtlVector<MemPage_t> m_MemPages; // +0x10
    uint32_t m_nPageSize;             // +0x28
    int32_t m_eRawAllocatorType;      // +0x2c
};
static_assert(sizeof(CEventSymbolBlockAllocator) == 0x30, "CEventSymbolBlockAllocator size");

// src: public/tier1/utlsymbollarge.h & work/include/source2/tier1/utlsymbollarge.h
class CEventSymbolTableLarge {
public:
    struct OwnerOffsetFunctor {
        ptrdiff_t m_nOwnerOffset;
        void SetOwner(const CEventSymbolTableLarge* pOwner) {
            m_nOwnerOffset = reinterpret_cast<const char*>(pOwner) - reinterpret_cast<const char*>(this);
        }
    };

    struct Hashtable {
        struct Entry_t {
            uint32_t m_nFlagsAndHash;
            UtlSymLargeId_t m_Key;
            void MarkInvalid() { m_nFlagsAndHash = 0x80000000u; }
        };

        struct TableMemory {
            TableMemory() = default;
            ~TableMemory();
            Entry_t* m_pMemory;
            int m_nAllocationCount;
            int m_nGrowSize;
        };

        explicit Hashtable(int nMinSize = 32)
            : m_table(), m_nUsed(0), m_nMinSize(nMinSize), m_bSizeLocked(false) {
            for (int i = 0; i < m_table.m_nAllocationCount; ++i) {
                m_table.m_pMemory[i].MarkInvalid();
            }
        }

        TableMemory m_table;         // +0x00
        int m_nUsed;                 // +0x10
        int m_nMinSize;              // +0x14
        bool m_bSizeLocked;          // +0x18
        OwnerOffsetFunctor m_eq;     // +0x20
        OwnerOffsetFunctor m_hash;   // +0x28
    };
    static_assert(sizeof(Hashtable) == 0x30, "Hashtable size");

    CEventSymbolTableLarge()
        : m_HashTable(32), m_MemBlocks(), m_MemBlockAllocator(8, 2048) {
        m_HashTable.m_eq.SetOwner(this);
        m_HashTable.m_hash.SetOwner(this);
    }
    ~CEventSymbolTableLarge(); // src: server.dll:0x76b130

    Hashtable m_HashTable;                           // +0x00
    CUtlVector<MemBlockHandle_t> m_MemBlocks;        // +0x30
    uint8_t m_Mutex;                                 // +0x48 guess: CThreadNullMutex
    CEventSymbolBlockAllocator m_MemBlockAllocator;  // +0x50
};
static_assert(sizeof(CEventSymbolTableLarge) == 0x80, "CEventSymbolTableLarge size");

// src: work/include/source2/gameeventmanager.h (CUtlEventMap)
template <typename K, typename T, typename I = int>
class CGameEventMap {
public:
    typedef bool (*LessFunc_t)(const K& lhs, const K& rhs);

    struct Node_t {
        K key;
        T elem;
    };
    struct TreeNode_t {
        I m_Left;
        I m_Right;
        I m_Parent;
        I m_Tag;
        Node_t m_Data;
    };

    explicit CGameEventMap(LessFunc_t lessFunc)
        : m_LessFunc(lessFunc)
        , m_Elements()
        , m_Root(static_cast<I>(-1))
        , m_NumElements(0)
        , m_FirstFree(static_cast<I>(-1))
        , m_LastAlloc(static_cast<I>(-1))
        , m_pElements(nullptr) {}
    ~CGameEventMap();

    LessFunc_t m_LessFunc;                  // +0x00
    CUtlMemory<TreeNode_t, I> m_Elements;   // +0x08
    I m_Root;                               // +0x18
    I m_NumElements;                        // +0x1c
    I m_FirstFree;                          // +0x20
    I m_LastAlloc;                          // +0x24
    TreeNode_t* m_pElements;                // +0x28
};
static_assert(sizeof(CGameEventMap<const char*, int, int>) == 0x30, "CGameEventMap size");

class IBaseInterface {
public:
    virtual ~IBaseInterface() {}
};

class IGameEventManager2 : public IBaseInterface {
public:
    virtual ~IGameEventManager2() {}
    virtual int LoadEventsFromFile(const char* filename) = 0;
    virtual void Reset() = 0;
};

extern CGameEventManager* g_pGameEventManager; // src: server.dll:0x12b3870

// src: public/tier0/threadtools.h (CThreadFastMutex: owner + depth)
class CEventFastMutex {
public:
    CEventFastMutex() : m_ownerID(0), m_depth(0) {}
    uint32_t m_ownerID;
    int m_depth;
};
static_assert(sizeof(CEventFastMutex) == 0x08, "CEventFastMutex size");

class CGameEventManager : public IGameEventManager2 {
public:
    CGameEventManager()
        : m_GameEvents()
        , m_Listeners()
        , m_EventFiles()
        , m_EventFileNames()
        , m_GameEventsMap(StringLessThan)
        , m_Mutex()
        , m_pReplayManager(nullptr) {
        if (!g_pGameEventManager) {
            g_pGameEventManager = this;
        }
        Reset();
    }
    ~CGameEventManager() override;

    int LoadEventsFromFile(const char* filename) override;
    void Reset() override; // src: server.dll:0x74a8a0

    CUtlVector<CGameEventDescriptor> m_GameEvents;       // +0x08
    CUtlVector<CGameEventCallback*> m_Listeners;         // +0x20
    CEventSymbolTableLarge m_EventFiles;                 // +0x38
    CUtlVector<uint16_t> m_EventFileNames;               // +0xb8
    CGameEventMap<const char*, int, int> m_GameEventsMap; // +0xd0
    CEventFastMutex m_Mutex;                             // +0x100
    void* m_pReplayManager;                              // +0x108
    bool m_bClientListenersChanged;                      // +0x110
};
static_assert(sizeof(CGameEventManager) == 0x118, "CGameEventManager size");
static_assert(offsetof(CGameEventManager, m_EventFiles) == 0x38, "m_EventFiles offset");
static_assert(offsetof(CGameEventManager, m_EventFileNames) == 0xb8, "m_EventFileNames offset");
static_assert(offsetof(CGameEventManager, m_GameEventsMap) == 0xd0, "m_GameEventsMap offset");
static_assert(offsetof(CGameEventManager, m_Mutex) == 0x100, "m_Mutex offset");
static_assert(offsetof(CGameEventManager, m_pReplayManager) == 0x108, "m_pReplayManager offset");

// server.dll:0x063170 (279 B) — dynamic initializer for s_GameEventManager (server.dll:0x11f6b50)
static CGameEventManager s_GameEventManager;
