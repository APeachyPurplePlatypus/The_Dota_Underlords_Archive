// src: server.dll Zero-Vcall Container Destructors Wave 37 (canonical 14.29.30148):
//      0x9dea90 CNavBreadthFirstSearch::`scalar deleting destructor' (247 B)
//      0x9f3930 CNavHashAndVec::~CNavHashAndVec (203 B)
//      0x6e53a0 CEntityLinkedPoolDerived::`scalar deleting destructor' (280 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utllinkedlist.h"
#include "source2/tier1/utlvector.h"

void operator delete(void* p, size_t nSize) noexcept; // src: server.dll:0xb7f090

// ============================================================================
// 1. server.dll:0x9dea90 (247 B) — CNavBreadthFirstSearch::`scalar deleting destructor'
// ============================================================================
class IStdFuncImpl37 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void DeleteThis(bool bDeallocate) = 0; // +0x20
};

class CStdFunc64W37 {
public:
    ~CStdFunc64W37() {
        if (m_pImpl) {
            m_pImpl->DeleteThis(m_pImpl != reinterpret_cast<IStdFuncImpl37*>(m_aStorage));
            m_pImpl = nullptr;
        }
    }
    uint64_t m_aStorage[7]; // +0x00..+0x37
    IStdFuncImpl37* m_pImpl; // +0x38
};
static_assert(sizeof(CStdFunc64W37) == 0x40, "CStdFunc64W37");

struct NavBFSHashEntry28W37_t {
    int32_t m_nHash;
    uint32_t m_aPayload[6];
};
static_assert(sizeof(NavBFSHashEntry28W37_t) == 0x1c, "NavBFSHashEntry28W37_t");

class CNavBFSHashtable28W37 {
public:
    ~CNavBFSHashtable28W37() {
        if (m_nElements != 0) {
            int32_t nRemaining = m_nElements;
            NavBFSHashEntry28W37_t* pEntries = m_Memory.Base();
            for (int32_t i = m_Memory.NumAllocated() - 1; i >= 0; --i) {
                if (pEntries[i].m_nHash >= 0) {
                    pEntries[i].m_nHash = static_cast<int32_t>(0x80000000);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nElements = 0;
        }
    }

    CUtlMemory<NavBFSHashEntry28W37_t> m_Memory;
    int32_t m_nElements;
    uint32_t m_nMinSize;
    uint64_t m_bSizeLocked;
};

class CPathCostBase {
public:
    virtual ~CPathCostBase() {}
    uint64_t m_nCostFlags; // +0x08
};
static_assert(sizeof(CPathCostBase) == 0x10, "CPathCostBase");

class CNavBreadthFirstSearch {
public:
    virtual ~CNavBreadthFirstSearch() {}

    CNavBFSHashtable28W37 m_htVisited; // +0x08..+0x27
    uint64_t m_nSearchFlags;           // +0x28..+0x2f
    CStdFunc64W37 m_fnFilter;          // +0x30..+0x6f
    CStdFunc64W37 m_fnVisitor;         // +0x70..+0xaf
    uint64_t m_nCostPad;               // +0xb0..+0xb7
    CPathCostBase m_PathCost;          // +0xb8..+0xc7
};
static_assert(sizeof(CNavBreadthFirstSearch) == 0xc8, "CNavBreadthFirstSearch");

void AnchorNavBFSDeletingDtor_9dea90(void* pRaw) {
    CNavBreadthFirstSearch* pObj = ::new (pRaw) CNavBreadthFirstSearch();
    delete pObj;
}

// ============================================================================
// 2. server.dll:0x9f3930 (203 B) — CNavHashAndVec::~CNavHashAndVec
// ============================================================================
struct NavHashEntry8_t {
    int32_t m_nHash;
    uint32_t m_nVal;
};
static_assert(sizeof(NavHashEntry8_t) == 8, "NavHashEntry8_t");

class CNavHashtable8 {
public:
    ~CNavHashtable8() {
        if (m_nElements != 0) {
            int32_t nRemaining = m_nElements;
            NavHashEntry8_t* pEntries = m_Memory.Base();
            for (int32_t i = m_Memory.NumAllocated() - 1; i >= 0; --i) {
                if (pEntries[i].m_nHash >= 0) {
                    pEntries[i].m_nHash = static_cast<int32_t>(0x80000000);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nElements = 0;
        }
    }

    CUtlMemory<NavHashEntry8_t> m_Memory;
    int32_t m_nElements;
    uint32_t m_nMinSize;
    uint64_t m_bSizeLocked;
};

class CNavHashAndVec {
public:
    ~CNavHashAndVec();

    CUtlVector<uint64_t> m_vecItems; // +0x00..+0x17
    uint64_t m_nNavFlags;            // +0x18..+0x1f
    CNavHashtable8 m_htLookup;       // +0x20..+0x3f
};
static_assert(offsetof(CNavHashAndVec, m_htLookup) == 0x20, "m_htLookup");

CNavHashAndVec::~CNavHashAndVec() {}

// ============================================================================
// 3. server.dll:0x6e53a0 (280 B) — CEntityLinkedPoolDerived::`scalar deleting destructor'
// ============================================================================
class CEntityLinkedPoolBase7D06F0 {
public:
    void* ScalarDeletingDtor(uint32_t nFlags); // src: server.dll:0x7d06f0
    uint64_t m_aBaseFields[0x440 / 8];         // +0x000..+0x43f
};
static_assert(sizeof(CEntityLinkedPoolBase7D06F0) == 0x440, "CEntityLinkedPoolBase7D06F0");

struct PoolMarkPair_t {
    void Reset() { m_nCurrentMark = m_nInitialMark; }
    uint32_t m_nCurrentMark;
    uint32_t m_nInitialMark;
};

class CEntityLinkedPoolDerived : public CEntityLinkedPoolBase7D06F0 {
public:
    void* CleanupAndDelete(uint32_t nFlags);

    CUtlLinkedList<uint32_t, uint16_t> m_listItems; // +0x440..+0x467
    uint32_t m_nPoolPad468;                         // +0x468
    PoolMarkPair_t m_Marks;                         // +0x46c..+0x473
};
static_assert(offsetof(CEntityLinkedPoolDerived, m_listItems) == 0x440, "m_listItems");
static_assert(offsetof(CEntityLinkedPoolDerived, m_Marks) == 0x46c, "m_Marks");

void* CEntityLinkedPoolDerived::CleanupAndDelete(uint32_t nFlags) {
    m_listItems.RemoveAll();
    m_listItems.m_Memory.Purge();
    m_listItems.m_pElements = m_listItems.m_Memory.Base();
    m_listItems.m_FirstFree = CUtlLinkedList<uint32_t, uint16_t>::InvalidIndex();
    m_listItems.m_NumAlloced = 0;
    m_listItems.m_LastAlloc = m_listItems.m_Memory.InvalidIterator();
    m_Marks.Reset();
    return ScalarDeletingDtor(nFlags);
}
