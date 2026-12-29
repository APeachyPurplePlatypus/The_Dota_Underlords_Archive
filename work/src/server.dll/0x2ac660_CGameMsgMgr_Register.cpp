// src: server.dll:0x2ac660 (363 B, called by global server message handler ctors at 0x016070..0x016340, 0x037080;
//      paired with CGameMsgMgr::Unregister at server.dll:0x2ac7d0; NewNode callee 0x2dae70 is
//      CUtlRBTree<CUtlMap<EDACGameMessages, IServerMessageBufferHandler*, int, CDefLess<EDACGameMessages>>::Node_t, int>::NewNode;
//      layout of CGameMsgMgr from singleton constructor server.dll:0x2a88d0).
//      guess: class name CGameMsgMgr (matching server.dll:0x2ac7d0) and method name Register.
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"

enum EDACGameMessages : int;
class IServerMessageBufferHandler;

template <class T, class I, typename L, class M>
static inline I RBTree_InsertAt(CUtlRBTree<T, I, L, M>& tree, I parent, bool leftchild, const T& insert) {
    I newNode = tree.NewNode(&insert);
    tree.LinkToParent(newNode, parent, leftchild);
    tree.InsertRebalance(newNode);
    ++tree.m_NumElements;
    return newNode;
}

template <class T, class I, typename L, class M>
static inline bool RBTree_FindInsertionPosition(const CUtlRBTree<T, I, L, M>& tree, const T& insert,
                                                I& parent, bool& leftchild) {
    I current = tree.m_Root;
    parent = CUtlRBTree<T, I, L, M>::InvalidIndex();
    leftchild = false;
    while (current != CUtlRBTree<T, I, L, M>::InvalidIndex()) {
        parent = current;
        if (tree.m_LessFunc(insert, tree.Element(current))) {
            leftchild = true;
            current = tree.LeftChild(current);
        } else if (tree.m_LessFunc(tree.Element(current), insert)) {
            leftchild = false;
            current = tree.RightChild(current);
        } else {
            return false;
        }
    }
    return true;
}

template <class T, class I, typename L, class M>
inline I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& insert) {
    I parent = InvalidIndex();
    bool leftchild = false;
    if (!RBTree_FindInsertionPosition(*this, insert, parent, leftchild)) {
        return RBTree_InsertAt(*this, parent, false, insert);
    }
    return RBTree_InsertAt(*this, parent, leftchild, insert);
}

// src: server.dll:0x2a88d0 (+0xa0..+0xcf subobject initialized with vtable 0xe9f570 and registered at 0x567cf0)
struct CGameMsgEventListener {
    void* m_pVtable;
    void* m_pListHead;
    int32_t m_nListenerState;
    int32_t m_nListenerFlags;
    void* m_pRegistration0;
    void* m_pRegistration1;
    void* m_pRegistration2;
};
static_assert(sizeof(CGameMsgEventListener) == 0x30, "CGameMsgEventListener size");

class CGameMsgMgr {
public:
    typedef CUtlMap<int, int, int, CDefLess<int>> StatsMap_t;
    typedef CUtlMap<EDACGameMessages, IServerMessageBufferHandler*, int, CDefLess<EDACGameMessages>> HandlerMap_t;

    // src: guess - registers a message handler for eMsgId if no handler is currently registered (server.dll:0x2ac660)
    void Register(EDACGameMessages eMsgId, IServerMessageBufferHandler* pHandler);

    StatsMap_t m_mapSentStats;                        // +0x00 (ctor 0x2a88d0)
    CUtlVector<void*> m_vecPendingBuffers;            // +0x30 (ctor 0x2a8994)
    StatsMap_t m_mapRecvStats;                        // +0x48 (ctor 0x2a89a8)
    int64_t m_nLastBufferId;                          // +0x78 (ctor 0x2a89c5)
    CUtlHashtable<uint64_t, void*> m_mapNetBuffers;   // +0x80 (ctor 0x2a89cb)
    CGameMsgEventListener m_EventListener;            // +0xa0 (ctor 0x2a8939)
    HandlerMap_t m_mapHandlers;                       // +0xd0 (ctor 0x2a8a1a, NewNode 0x2dae70)
};
static_assert(offsetof(CGameMsgMgr, m_mapHandlers) == 0xd0, "CGameMsgMgr::m_mapHandlers");

// server.dll:0x2ac660
void CGameMsgMgr::Register(EDACGameMessages eMsgId, IServerMessageBufferHandler* pHandler) {
    if (m_mapHandlers.FindKey(eMsgId) != m_mapHandlers.InvalidIndex())
        return;

    m_mapHandlers.InsertWithDupes(eMsgId, pHandler);
}
