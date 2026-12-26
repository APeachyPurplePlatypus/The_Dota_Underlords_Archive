// src: RTTI (.?AVCVScriptGameEventListener@@, .?AVCGameEventListener@@, .?AVIGameEventListener2@@;
//      vtable server.dll:0xe359d0, base vtables 0xc8cc20 / 0xc8cc08); tier1 CUtlRBTree(32, 32, lessFunc).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/tier1/utlrbtree.h"

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    CGameEventListener() : m_bRegisteredForEvents(false) {}
    virtual ~CGameEventListener() {}

    bool m_bRegisteredForEvents; // +0x08
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");

// guess: entry struct stored in CVScriptGameEventListener's RBTree (16 B data -> 24 B node)
struct ScriptGameEventListenerEntry_t {
    uint64_t m_nListenerId; // +0x00
    void* m_pCallbackData;  // +0x08
};
static_assert(sizeof(UtlRBTreeNode_t<ScriptGameEventListenerEntry_t, unsigned short>) == 24, "RBTree node size");

bool ScriptGameEventListenerLess(const ScriptGameEventListenerEntry_t& a, const ScriptGameEventListenerEntry_t& b); // src: server.dll:0x09a850

class CVScriptGameEventListener : public CGameEventListener {
public:
    CVScriptGameEventListener() : m_Listeners(32, 32, ScriptGameEventListenerLess) {}

    CUtlRBTree<ScriptGameEventListenerEntry_t, unsigned short> m_Listeners; // +0x10
};
static_assert(offsetof(CVScriptGameEventListener, m_Listeners) == 0x10, "CVScriptGameEventListener::m_Listeners");

// server.dll:0x058090 (92 B) — dynamic initializer for g_VScriptGameEventListener
static CVScriptGameEventListener g_VScriptGameEventListener;
