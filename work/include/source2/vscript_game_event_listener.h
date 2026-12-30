#pragma once
// src: RTTI (.?AVCVScriptGameEventListener@@, .?AVCGameEventListener@@, .?AVIGameEventListener2@@);
//      imp:tier0.dll!g_pMemAlloc; disasm server.dll:0x40d390, 0x40d600 & client.dll:0x2cc760, 0x2cc9d0.
// Canonical Source 2 CVScriptGameEventListener header (reuses read-only gameeventlistener.h).

#include "source2/gameeventlistener.h"
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlrbtree.h"
#include "source2/tier1/utlvector.h"
#include "source2/vscript/hscript.h"

// src: client.dll:0x2cc8b0..0x2cc964, server.dll:0x40d4e0..0x40d594 (24 B stride: callback, context, listener ID)
struct VScriptGameEventListenerEntry_t { // guess: name
    HSCRIPT m_hCallback;    // +0x00
    HSCRIPT m_hContext;     // +0x08
    int32_t m_nListenerID;  // +0x10
};
static_assert(sizeof(VScriptGameEventListenerEntry_t) == 0x18, "VScriptGameEventListenerEntry_t size");

// src: client.dll:0x2cc782..0x2cc804, 0x2cc9d0, 0x2d2850; CUtlMap<int, CUtlVector<VScriptGameEventListenerEntry_t>*, unsigned short>
//      Purge() is kept out-of-line so ~CVScriptGameEventListener (work/src/tus/vscript_game_event_listener.cpp,
//      14.29.30037 without /Ob3) inlines ~CVScriptEventTree and emits the shipped call to Purge + ~CUtlMemory.
struct CVScriptEventTree {
    typedef CUtlVector<VScriptGameEventListenerEntry_t> ListenerList_t;
    typedef bool (*LessFunc_t)(const int& lhs, const int& rhs);
    struct Data_t {
        int m_Key;
        ListenerList_t* m_pList;
    };
    typedef UtlRBTreeNode_t<Data_t, unsigned short> Node_t;

    static unsigned short InvalidIndex() { return static_cast<unsigned short>(~0u); }

    unsigned short LeftChild(unsigned short i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }
    unsigned short RightChild(unsigned short i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Right : InvalidIndex(); }

    unsigned short FindKey(const int& key) const {
        const LessFunc_t& lessFunc = m_LessFunc;
        unsigned short current = m_Root;
        while (current != InvalidIndex()) {
            if (lessFunc(key, m_Elements[current].m_Data.m_Key))
                current = LeftChild(current);
            else if (lessFunc(m_Elements[current].m_Data.m_Key, key))
                current = RightChild(current);
            else
                break;
        }
        return current;
    }

    ListenerList_t* Element(unsigned short i) { return m_Elements[i].m_Data.m_pList; }

    void RemoveAll(); // src: client.dll:0x2d2850, server.dll:0x09a860
    ~CVScriptEventTree() {
        RemoveAll();
    }

    LessFunc_t m_LessFunc;                           // +0x00 (obj +0x10)
    CUtlMemory<Node_t, unsigned short> m_Elements;   // +0x08 (obj +0x18)
    unsigned short m_Root;                           // +0x18 (obj +0x28)
    unsigned short m_NumElements;                    // +0x1a (obj +0x2a)
    unsigned short m_FirstFree;                      // +0x1c (obj +0x2c)
    unsigned short m_LastAlloc;                      // +0x1e (obj +0x2e)
    Node_t* m_pElements;                             // +0x20 (obj +0x30)
};
static_assert(sizeof(CVScriptEventTree::Node_t) == 0x18, "CVScriptEventTree::Node_t size");
static_assert(sizeof(CVScriptEventTree) == 0x28, "CVScriptEventTree size");

class CVScriptGameEventListener : public CGameEventListener {
public:
    typedef CVScriptEventTree::ListenerList_t ListenerList_t;

    CVScriptGameEventListener();

    void FireGameEvent(IGameEvent* pEvent) override; // src: client.dll:0x2cc760, server.dll:0x40d390 (615 B)

    CVScriptEventTree m_Listeners; // +0x10..+0x38
    int32_t m_nNextListenerID;     // +0x38 guess: trailing state before mutex (sizeof == 0x50 in 0x2cca57)
    CThreadFastMutex m_Mutex;      // +0x40..+0x50 guess: trailing state (trivial dtor, sizeof == 0x50 in 0x2cca57)
};
static_assert(offsetof(CVScriptGameEventListener, m_Listeners) == 0x10, "CVScriptGameEventListener::m_Listeners offset");
static_assert(sizeof(CVScriptGameEventListener) == 0x50, "CVScriptGameEventListener size");
