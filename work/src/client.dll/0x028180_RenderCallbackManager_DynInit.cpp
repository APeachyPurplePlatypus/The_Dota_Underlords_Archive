// src: disasm client.dll:0x028180 (162 B) - dynamic initializer for g_RenderCallbackManager (client.dll:0x1150720)
//      atexit dtor client.dll:0xc73930 (223 B), CUtlFixedMemory::Grow client.dll:0x2f2560, RemoveAll client.dll:0x2d81c0
//      layout cross-checked against work/include/source2/client_render_callbacks.h

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier1/utlvector.h"

struct RenderCallbackEntry_t {
    void* m_pObject;               // +0x00
    void (*m_pFunction)();         // +0x08
    uint64_t m_nMeshGroupMask;     // +0x10
    uint64_t m_nReserved18;        // +0x18
    void* m_pUserData;             // +0x20
    uint64_t m_nReserved28[4];     // +0x28
    uint32_t m_nLightGroup;        // +0x48
    uint8_t m_bEnabled : 1;        // +0x4c
    uint8_t m_bRegistered : 1;
    uint16_t m_nFlags4E : 2;       // +0x4e
    uint16_t m_nSplitscreenFlags : 4;
    int16_t m_nForceLOD : 4;
    int m_nFrame;                  // +0x50
    int m_nActiveIndex : 24;       // +0x54
    int m_nLayer : 8;              // +0x57
};
static_assert(sizeof(RenderCallbackEntry_t) == 0x58, "RenderCallbackEntry_t size");

template <class T>
class CUtlFixedMemoryInit {
public:
    struct BlockHeader_t {
        BlockHeader_t* m_pNext;
        intptr_t m_nBlockSize;
    };

    class Iterator_t {
    public:
        Iterator_t() : m_pBlockHeader(nullptr), m_nIndex(0) {}
        Iterator_t(BlockHeader_t* p, intptr_t i) : m_pBlockHeader(p), m_nIndex(i) {}
        BlockHeader_t* m_pBlockHeader;
        intptr_t m_nIndex;
    };

    CUtlFixedMemoryInit(int nGrowSize = 0, int nInitSize = 0)
        : m_pBlocks(nullptr), m_nAllocationCount(0), m_nGrowSize(nGrowSize) {
        Grow(nInitSize);
    }

    ~CUtlFixedMemoryInit() {
        Purge();
    }

    void Grow(int num); // src: client.dll:0x2f2560

    void Purge() {
        if (!m_pBlocks)
            return;
        for (BlockHeader_t* pBlock = m_pBlocks; pBlock; ) {
            BlockHeader_t* pFree = pBlock;
            pBlock = pBlock->m_pNext;
            g_pMemAlloc->Free(pFree);
        }
        m_pBlocks = nullptr;
        m_nAllocationCount = 0;
    }

    BlockHeader_t* m_pBlocks;
    int m_nAllocationCount;
    int m_nGrowSize;
};

template <class T>
class CUtlFixedLinkedListInit {
public:
    struct ListElem_t {
        T m_Element;
        intptr_t m_Previous;
        intptr_t m_Next;
    };

    CUtlFixedLinkedListInit(int nGrowSize = 0, int nInitSize = 0)
        : m_Memory(nGrowSize, nInitSize) {
        m_Head = 0;
        m_Tail = 0;
        m_FirstFree = 0;
        m_ElementCount = 0;
        m_LastAlloc.m_pBlockHeader = nullptr;
        m_LastAlloc.m_nIndex = 0;
        m_TotalElements = 0;
    }

    ~CUtlFixedLinkedListInit() {
        RemoveAll();
    }

    void RemoveAll(); // src: client.dll:0x2d81c0

    CUtlFixedMemoryInit<ListElem_t> m_Memory;
    intptr_t m_Head;
    intptr_t m_Tail;
    intptr_t m_FirstFree;
    intptr_t m_ElementCount;
    intptr_t m_TotalElements;
    typename CUtlFixedMemoryInit<ListElem_t>::Iterator_t m_LastAlloc;
};

// src: guess - global render callback manager at client.dll:0x1150720
class CRenderCallbackManager {
public:
    enum { NUM_LAYERS = 4 };

    CRenderCallbackManager()
        : m_nTotalActive(0)
        , m_bActive(true) {
        memset(m_nFrame, 0, sizeof(m_nFrame));
    }

    CUtlVector<RenderCallbackEntry_t*> m_Active[NUM_LAYERS][2]; // +0x000
    CUtlFixedLinkedListInit<RenderCallbackEntry_t> m_Entries;   // +0x0c0
    uint64_t m_nTotalActive;                                    // +0x108
    int m_nFrame[NUM_LAYERS];                                   // +0x110
    bool m_bActive;                                             // +0x120
};
static_assert(offsetof(CRenderCallbackManager, m_Entries) == 0x0c0, "m_Entries");
static_assert(offsetof(CRenderCallbackManager, m_nTotalActive) == 0x108, "m_nTotalActive");
static_assert(offsetof(CRenderCallbackManager, m_nFrame) == 0x110, "m_nFrame");
static_assert(offsetof(CRenderCallbackManager, m_bActive) == 0x120, "m_bActive");

CRenderCallbackManager g_RenderCallbackManager;
