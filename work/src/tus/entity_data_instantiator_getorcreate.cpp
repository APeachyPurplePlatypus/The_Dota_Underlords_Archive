// src: RTTI (.?AV?$CEntityDataInstantiator@Uvphysicsupdateai_t@@@@,
//      .?AV?$CEntityDataInstantiator@UModelScale@@@@,
//      .?AV?$CEntityDataInstantiator@Ugroundlink_t@@@@,
//      .?AV?$CEntityDataInstantiator@Uphysicspushlist_t@@@@,
//      .?AV?$CEntityDataInstantiator@VCWatcherList@@@@ in server.dll & client.dll);
//      public Source SDK game/server/physics_main.cpp (physicspushlist_t, MAX_PUSHED_ENTS=32),
//      game/shared/positionwatcher.cpp (CWatcherList, g_WatcherList), tier1/utlmultilist.h (CUtlMultiList);
//      work/include/source2/entity_data_instantiator.h & tier1/utlhashtable.h (5-arg DoInsert).
// Authentic /GL LTCG entity data instantiator group (dead 5th arg to CUtlHashtable::DoInsert,
// and dead `this` arg to static g_WatcherList.DestroyList in CWatcherList::DestroyData).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#define SOURCE2_NO_GLOBAL_DELETE // shipped CWatcherList::DestroyData calls sized ::operator delete out of line
#define GAME_DLL
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>

#include "source2/entity_data_instantiator.h"
#include "source2/server_entities.h"
#include "source2/tier1/utllinkedlist.h"

// src: public Source SDK tier1/utlhashtable.h Mix32HashFunctor (key hash for CBaseEntity* table)
static inline uint32_t HashEntityPtr(CBaseEntity* entity)
{
    return Mix32HashFunctor()(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(entity)));
}

// src: RTTI vphysicsupdateai_t; 0x0c-byte zero-initialized allocation at server.dll:0x76a6a6 / client.dll:0x71ce66
struct vphysicsupdateai_t {
    vphysicsupdateai_t() : m_a(0), m_b(0), m_c(0) {}
    int32_t m_a; // src: guess - zero-initialized in ctor
    int32_t m_b; // src: guess - zero-initialized in ctor
    int32_t m_c; // src: guess - zero-initialized in ctor
};
static_assert(sizeof(vphysicsupdateai_t) == 0x0c, "vphysicsupdateai_t");

// src: RTTI ModelScale; 0x10-byte allocation at server.dll:0x76acaa / client.dll:0x71d46a (1.0f, 1.0f, 0.0f, 0.0f)
struct ModelScale {
    ModelScale() : m_flStartScale(1.0f), m_flEndScale(1.0f), m_flStartTime(0.0f), m_flDuration(0.0f) {}
    float m_flStartScale; // src: guess - initialized to 1.0f
    float m_flEndScale;   // src: guess - initialized to 1.0f
    float m_flStartTime;  // src: guess - initialized to 0.0f
    float m_flDuration;   // src: guess - initialized to 0.0f
};
static_assert(sizeof(ModelScale) == 0x10, "ModelScale");

// src: RTTI groundlink_t; public Source SDK game/shared/groundlink.h; 0x18-byte pool alloc at server.dll:0x76b093
struct groundlink_t {
    groundlink_t() : entity(CEntityHandle::INVALID_EHANDLE_INDEX), nextLink(nullptr), prevLink(nullptr) {}
    CEntityHandle entity;
    groundlink_t* nextLink;
    groundlink_t* prevLink;
};
static_assert(sizeof(groundlink_t) == 0x18, "groundlink_t");

// src: server.dll:0x76b093 (Alloc), server.dll:0xbee110 (Free)
class CUtlMemoryPool {
public:
    void* Alloc();
    void Free(void* block);
};
extern CUtlMemoryPool g_GroundLinkPool; // src: server.dll:0x1282b98

// src: RTTI physicspushlist_t; public Source SDK game/server/physics_main.cpp (MAX_PUSHED_ENTS = 32, sizeof 0x220)
struct physicspushlist_t {
    physicspushlist_t()
    {
        memset(this, 0, sizeof(*this));
    }
    float localMoveTime;            // +0x00
    Vector localOrigin;             // +0x04
    QAngle localAngles;             // +0x10
    int pushedCount;                // +0x1c
    CEntityHandle pushedEnts[32];   // +0x20..+0xa0
    Vector pushedOrigins[32];       // +0xa0..+0x220
};
static_assert(offsetof(physicspushlist_t, pushedEnts) == 0x20, "pushedEnts");
static_assert(sizeof(physicspushlist_t) == 0x220, "physicspushlist_t");

// src: public Source SDK game/shared/positionwatcher.cpp & tier1/utlmultilist.h
class IWatcherCallback;
struct watcher_t {
    CBaseHandle hWatcher;
    IWatcherCallback* pWatcherCallback;
};

// src: public Source SDK tier1/utlmultilist.h (CUtlMultiList<T, I>)
template <class T, class I = unsigned short>
class CUtlMultiList {
public:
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

    bool IsInList(I elem) const
    {
        if (elem >= m_nMaxElement)
            return false;
        return m_Memory[elem].m_Previous != elem;
    }

    I CreateList()
    {
        I list = m_List.AddToTail();
        m_List[list].m_Head = m_List[list].m_Tail = InvalidIndex();
        m_List[list].m_Count = 0;
        return list;
    }

    void Unlink(I list, I elem)
    {
        if (IsInList(elem)) {
            ListElem_t* pBase = m_Memory.Base();
            ListElem_t* pOldElem = &pBase[elem];
            if (pOldElem->m_Previous != InvalidIndex()) {
                pBase[pOldElem->m_Previous].m_Next = pOldElem->m_Next;
            } else {
                m_List[list].m_Head = pOldElem->m_Next;
            }
            if (pOldElem->m_Next != InvalidIndex()) {
                m_Memory[pOldElem->m_Next].m_Previous = pOldElem->m_Previous;
            } else {
                m_List[list].m_Tail = pOldElem->m_Previous;
            }
            pOldElem->m_Previous = pOldElem->m_Next = elem;
            --m_List[list].m_Count;
            if (m_pListIndex) {
                m_pListIndex[elem] = InvalidIndex();
            }
        }
    }

    void FreeNode(I elem)
    {
        m_Memory[elem].m_Next = m_FirstFree;
        m_FirstFree = elem;
        --m_ElementCount;
    }

    void Remove(I list, I elem)
    {
        Unlink(list, elem);
        FreeNode(elem);
    }

    void RemoveAll(I list)
    {
        I head = m_List[list].m_Head;
        while (head != InvalidIndex()) {
            I next = m_Memory[head].m_Next;
            Remove(list, head);
            head = next;
        }
    }

    void DestroyList(I list)
    {
        RemoveAll(list);
        m_List.Remove(list);
    }

    CUtlMemory<ListElem_t, I> m_Memory;
    CUtlLinkedList<List_t, I> m_List;
    I* m_pListIndex;
    I m_FirstFree;
    I m_ElementCount;
    int m_nMaxElement;
};

// src: public Source SDK game/shared/positionwatcher.cpp (file-scope static g_WatcherList, server.dll:0x11f9760)
static CUtlMultiList<watcher_t, unsigned short> g_WatcherList;

// src: RTTI CWatcherList; public Source SDK game/shared/positionwatcher.cpp (sizeof 2)
class CWatcherList {
public:
    CWatcherList() { m_list = g_WatcherList.CreateList(); }
    ~CWatcherList() { g_WatcherList.DestroyList(m_list); }
    unsigned short m_list;
};
static_assert(sizeof(CWatcherList) == 2, "CWatcherList");

// src: RTTI CEntityDataInstantiator<vphysicsupdateai_t> slot 2, server.dll:0x76a670 / client.dll:0x71ce30 (196 B)
template <>
vphysicsupdateai_t* CEntityDataInstantiator<vphysicsupdateai_t>::GetOrCreateData(CBaseEntity* entity)
{
    int i = m_Data.Find(entity);
    if (!m_Data.IsValidHandle(i)) {
        vphysicsupdateai_t* pData = new vphysicsupdateai_t();
        i = m_Data.DoInsert(entity, pData, HashEntityPtr(entity), nullptr);
    }
    return m_Data.m_table[i].m_Data;
}

// src: RTTI CEntityDataInstantiator<ModelScale> slot 2, server.dll:0x76ac70 / client.dll:0x71d430 (212 B)
template <>
ModelScale* CEntityDataInstantiator<ModelScale>::GetOrCreateData(CBaseEntity* entity)
{
    int i = m_Data.Find(entity);
    if (!m_Data.IsValidHandle(i)) {
        ModelScale* pData = new ModelScale();
        i = m_Data.DoInsert(entity, pData, HashEntityPtr(entity), nullptr);
    }
    return m_Data.m_table[i].m_Data;
}

// src: RTTI CEntityDataInstantiator<groundlink_t> slot 2, server.dll:0x76b060 / client.dll:0x71d580 (204 B)
template <>
groundlink_t* CEntityDataInstantiator<groundlink_t>::GetOrCreateData(CBaseEntity* entity)
{
    int i = m_Data.Find(entity);
    if (!m_Data.IsValidHandle(i)) {
        void* pMem = g_GroundLinkPool.Alloc();
        groundlink_t* pData = pMem ? new (pMem) groundlink_t() : nullptr;
        i = m_Data.DoInsert(entity, pData, HashEntityPtr(entity), nullptr);
    }
    return m_Data.m_table[i].m_Data;
}

// src: RTTI CEntityDataInstantiator<physicspushlist_t> slot 2, server.dll:0x76a7f0 / client.dll:0x71cfb0 (362 B)
template <>
physicspushlist_t* CEntityDataInstantiator<physicspushlist_t>::GetOrCreateData(CBaseEntity* entity)
{
    int i = m_Data.Find(entity);
    if (!m_Data.IsValidHandle(i)) {
        physicspushlist_t* pData = new physicspushlist_t();
        i = m_Data.DoInsert(entity, pData, HashEntityPtr(entity), nullptr);
    }
    return m_Data.m_table[i].m_Data;
}

// src: RTTI CEntityDataInstantiator<CWatcherList> slot 2, server.dll:0x76a9f0 / client.dll:0x71d1b0 (522 B)
template <>
CWatcherList* CEntityDataInstantiator<CWatcherList>::GetOrCreateData(CBaseEntity* entity)
{
    int i = m_Data.Find(entity);
    if (!m_Data.IsValidHandle(i)) {
        CWatcherList* pData = new CWatcherList();
        i = m_Data.DoInsert(entity, pData, HashEntityPtr(entity), nullptr);
    }
    return m_Data.m_table[i].m_Data;
}

// src: RTTI CEntityDataInstantiator<CWatcherList> slot 3, server.dll:0x76a960 / client.dll:0x71d120 (130 B)
template <>
void CEntityDataInstantiator<CWatcherList>::DestroyData(CBaseEntity* entity)
{
    int i = m_Data.Find(entity);
    if (m_Data.IsValidHandle(i)) {
        delete m_Data.m_table[i].m_Data;
        m_Data.RemoveAt(i);
    }
}
