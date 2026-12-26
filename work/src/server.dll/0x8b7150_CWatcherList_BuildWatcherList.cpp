// src: str (watcher_t from CUtlMultiList<struct watcher_t,unsigned short>::List_t in server.dll:0x8cce90);
//      guess - CWatcherList::BuildWatcherList walks g_WatcherList (0x11f9760) for m_list,
//              copies live watcher callbacks into a 1024-entry buffer, and removes stale entity entries

#include "../../include/source2/tier1/utllinkedlist.h"
#include "include/w174_dac_entity_lookup.h"

class IWatcherCallback;

struct watcher_t {
    CBaseHandle hWatcher;
    IWatcherCallback* pWatcherCallback;
};
static_assert(sizeof(watcher_t) == 16, "watcher_t size");

template <class T, class I = unsigned short>
class CUtlMultiList {
public:
    typedef I ListHandle_t;

    struct List_t {
        I m_Head;
        I m_Tail;
        I m_Count;
    };

    struct ListElem_t {
        T m_Element;
        I m_Previous;
        I m_Next;
    };

    static I InvalidIndex() { return static_cast<I>(~0); }

    I Head(ListHandle_t list) const { return m_List.Element(list).m_Head; }
    I Next(I elem) const { return m_Memory[elem].m_Next; }
    T& Element(I elem) { return m_Memory[elem].m_Element; }
    const T& Element(I elem) const { return m_Memory[elem].m_Element; }

    bool IsInList(I elem) const {
        if (static_cast<int>(elem) >= m_nMaxElement)
            return false;
        return m_Memory[elem].m_Previous != elem;
    }

    void Unlink(ListHandle_t list, I elem) {
        if (IsInList(elem)) {
            ListElem_t* pOldElem = &m_Memory[elem];
            if (pOldElem->m_Previous != InvalidIndex())
                m_Memory[pOldElem->m_Previous].m_Next = pOldElem->m_Next;
            else
                m_List[list].m_Head = pOldElem->m_Next;

            if (pOldElem->m_Next != InvalidIndex())
                m_Memory[pOldElem->m_Next].m_Previous = pOldElem->m_Previous;
            else
                m_List[list].m_Tail = pOldElem->m_Previous;

            pOldElem->m_Previous = pOldElem->m_Next = elem;
            --m_List[list].m_Count;
            if (m_pListIndex)
                m_pListIndex[elem] = InvalidIndex();
        }
    }

    void Free(I elem) {
        m_Memory[elem].m_Next = m_FirstFree;
        --m_ElementCount;
        m_FirstFree = elem;
    }

    void Remove(ListHandle_t list, I elem) {
        Unlink(list, elem);
        Free(elem);
    }

    CUtlMemory<ListElem_t, I> m_Memory;
    CUtlLinkedList<List_t, I> m_List;
    I* m_pListIndex;
    I m_FirstFree;
    I m_ElementCount;
    int m_nMaxElement;
};

typedef CUtlMultiList<watcher_t, unsigned short> WatcherMultiList_t;
static_assert(sizeof(WatcherMultiList_t::ListElem_t) == 24, "ListElem_t size");
static_assert(offsetof(WatcherMultiList_t, m_List) == 0x10, "m_List offset");
static_assert(offsetof(WatcherMultiList_t, m_pListIndex) == 0x38, "m_pListIndex offset");
static_assert(offsetof(WatcherMultiList_t, m_FirstFree) == 0x40, "m_FirstFree offset");
static_assert(offsetof(WatcherMultiList_t, m_ElementCount) == 0x42, "m_ElementCount offset");
static_assert(offsetof(WatcherMultiList_t, m_nMaxElement) == 0x44, "m_nMaxElement offset");

extern CUtlMultiList<watcher_t, unsigned short> g_WatcherList;

class CWatcherList {
public:
    int BuildWatcherList(IWatcherCallback** __restrict pOutputList);
    unsigned short m_list;
};

int CWatcherList::BuildWatcherList(IWatcherCallback** __restrict pOutputList) {
    int nCount = 0;
    unsigned short node = g_WatcherList.Head(m_list);
    while (node != g_WatcherList.InvalidIndex()) {
        watcher_t& watcher = g_WatcherList.Element(node);
        unsigned short next = g_WatcherList.Next(node);
        if (EntityFromHandle(watcher.hWatcher) != nullptr) {
            pOutputList[nCount++] = watcher.pWatcherCallback;
            if (nCount >= 1024)
                return nCount;
        } else {
            g_WatcherList.Remove(m_list, node);
        }
        node = next;
    }
    return nCount;
}
