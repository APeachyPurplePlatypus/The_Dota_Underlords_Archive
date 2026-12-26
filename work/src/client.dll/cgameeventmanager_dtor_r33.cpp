// src: RTTI (.?AVCGameEventManager@@) / Reset() at client.dll:0x7094e0
// client.dll:0x709270 (617 B, build 552) - CGameEventManager::~CGameEventManager

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlmemory.h"

template <class T>
struct EventUtlVector {
    int m_Size;            // +0x00
    CUtlMemory<T> m_Memory; // +0x08

    ~EventUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(EventUtlVector<void*>) == 0x18, "EventUtlVector");

struct EventListenerNode_t {
    int m_Left;        // +0x00
    int m_Right;       // +0x04
    int m_Parent;      // +0x08
    int m_Tag;         // +0x0c
    uint64_t m_Key;    // +0x10
    uint64_t m_Value;  // +0x18
};
static_assert(sizeof(EventListenerNode_t) == 0x20, "EventListenerNode_t");

struct EventListenerTree_t {
    typedef CUtlMemory<EventListenerNode_t, int> Mem_t;

    void* m_LessFunc;              // +0x00
    Mem_t m_Elements;              // +0x08
    int m_Root;                    // +0x18
    int m_NumElements;             // +0x1c
    int m_FirstFree;               // +0x20
    Mem_t::Iterator_t m_LastAlloc; // +0x24

    void ReleaseEntries(); // src: client.dll:0x6b0ca0

    static int InvalidIndex() { return -1; }
    int LeftChild(int i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }
    void SetLeftChild(int i, int child) { m_Elements[i].m_Left = child; }
    void SetRightChild(int i, int child) { m_Elements[i].m_Right = child; }

    bool IsValidIndex(int i) const {
        if (!m_Elements.IsIdxValid(i)) {
            return false;
        }
        if (m_Elements.IsIdxAfter(i, m_LastAlloc)) {
            return false;
        }
        return LeftChild(i) != i;
    }

    void RemoveAll() {
        if (m_LastAlloc.index == InvalidIndex()) {
            return;
        }
        for (Mem_t::Iterator_t it = m_Elements.First(); it.index != InvalidIndex(); it = m_Elements.Next(it)) {
            int i = m_Elements.GetIndex(it);
            if (IsValidIndex(i)) {
                SetRightChild(i, m_FirstFree);
                SetLeftChild(i, i);
                m_FirstFree = i;
            }
            if (it.index == m_LastAlloc.index) {
                break;
            }
        }
        m_Root = InvalidIndex();
        m_NumElements = 0;
    }

    void Purge() {
        RemoveAll();
        m_FirstFree = InvalidIndex();
        m_Elements.Purge();
        m_LastAlloc = m_Elements.InvalidIterator();
    }

    ~EventListenerTree_t() {
        ReleaseEntries();
        Purge();
    }
};
static_assert(sizeof(EventListenerTree_t) == 0x28, "EventListenerTree_t");

struct EventDescriptorList_t {
    void* m_pItems;                // +0x00
    CUtlMemory<uint8_t> m_Mem;     // +0x08

    void DestroyEntries(); // src: client.dll:0x71fd00

    ~EventDescriptorList_t() {
        DestroyEntries();
    }
};
static_assert(sizeof(EventDescriptorList_t) == 0x18, "EventDescriptorList_t");

struct EventStringPool_t {
    uint64_t m_a;
    uint64_t m_b;
    uint64_t m_c;
    uint64_t m_d;
    uint64_t m_e;
    uint64_t m_f;
};
static_assert(sizeof(EventStringPool_t) == 0x30, "EventStringPool_t");

struct EventDescriptorMap_t {
    CUtlMemory<uint64_t> m_TableMem; // +0x00
    int m_nCount;                    // +0x10
    int m_nReserved14;               // +0x14
    uint64_t m_nField18;             // +0x18
    uint64_t m_nField20;             // +0x20
    uint64_t m_nField28;             // +0x28
    EventUtlVector<void*> m_Entries; // +0x30
    uint64_t m_nField48;             // +0x48
    EventStringPool_t m_Pool;        // +0x50

    ~EventDescriptorMap_t(); // src: client.dll:0x71d650
};
static_assert(sizeof(EventDescriptorMap_t) == 0x80, "EventDescriptorMap_t");

class IBaseInterface {
public:
    virtual ~IBaseInterface() {}
};

class IGameEventManager2 : public IBaseInterface {
};

class CGameEventManager;
extern CGameEventManager* g_pGameEventManager; // src: client.dll:0x118d6a0

class CGameEventManager : public IGameEventManager2 {
public:
    void Reset(); // src: client.dll:0x7094e0
    ~CGameEventManager() override;

    EventDescriptorList_t m_List08;     // +0x08
    EventUtlVector<void*> m_Vec20;      // +0x20
    EventDescriptorMap_t m_Map38;       // +0x38
    EventUtlVector<void*> m_VecB8;      // +0xb8
    EventListenerTree_t m_ListenersD0;  // +0xd0
};
static_assert(offsetof(CGameEventManager, m_List08) == 0x08, "m_List08");
static_assert(offsetof(CGameEventManager, m_Vec20) == 0x20, "m_Vec20");
static_assert(offsetof(CGameEventManager, m_Map38) == 0x38, "m_Map38");
static_assert(offsetof(CGameEventManager, m_VecB8) == 0xb8, "m_VecB8");
static_assert(offsetof(CGameEventManager, m_ListenersD0) == 0xd0, "m_ListenersD0");

CGameEventManager::~CGameEventManager() {
    Reset();
    if (g_pGameEventManager == this) {
        g_pGameEventManager = nullptr;
    }
}
