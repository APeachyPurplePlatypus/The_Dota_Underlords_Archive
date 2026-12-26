// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utllinkedlist.h`,
//            "CUtlLinkedList overflow! (exhausted memory allocator)\n",
//            and embedded MSVC __FUNCTION__ `CUtlLinkedList<struct CUtlMultiList<struct watcher_t,unsigned short>::List_t,...>::AllocInternal`);
//      verified against server.dll:0x8cce90 (650 B, 3 CHAININFO chunks) and client.dll:0x885380 (650 B)
//      on MSVC 14.29.30037 --profile valve (0 extra flags).

#include "../../include/source2/tier1/utllinkedlist.h"

struct watcher_t;

// Source 2 CUtlMultiList<T, I> (tier1/utlmultilist.h)
template <class T, class I>
class CUtlMultiList {
public:
    struct List_t {
        I m_Head;
        I m_Tail;
        I m_Count;
    };
};
static_assert(sizeof(CUtlMultiList<watcher_t, unsigned short>::List_t) == 6, "CUtlMultiList::List_t size");

template unsigned short CUtlLinkedList<CUtlMultiList<watcher_t, unsigned short>::List_t, unsigned short>::AllocInternal(bool);
