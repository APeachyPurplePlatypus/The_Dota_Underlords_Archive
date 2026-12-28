#pragma once
// How a loop mode or the engine interface raises an event of IGameSystem (client.dll, server.dll and host.dll).
// src: RTTI (.?AUIVTableIndexCalculator@@, .?AVCDontUseThisGameSystem@@, vtables client.dll:0xd6e400 and 0xd6e1e8); the listeners
//      are filled by CGameSystemEventDispatcher (host_gamesystem_events.h), one list per vtable slot of the event.
#include "source2/entity_common.h"
#include "source2/tier1/utlvector.h"

class CGameSystemEventDispatcher; // host_gamesystem_events.h

extern CGameSystemEventDispatcher* g_pGameSystemEventDispatcher;   // src: client.dll:0x1182f50, server.dll:0x12a8808, host.dll:0x3b74c0; guess: name
extern CUtlVector<CUtlVector<IGameSystem*>> g_GameSystemListeners; // src: client.dll:0x114bbc8, server.dll:0x1277c40; guess: name
// The listeners of the systems that also run while no loop mode is active. src: client.dll:0x114bc68, server.dll:0x1277c58,
// host.dll:0x3b5c40; guess: name
extern CUtlVector<CUtlVector<IGameSystem*>> g_OutOfGameSystemListeners;

// src: RTTI. A vtable whose entry N returns N: a call through a member pointer on it tells the slot of that member.
struct IVTableIndexCalculator {
    IVTableIndexCalculator() {}
#define VTABLE_INDEX_SLOT(index) virtual int Slot##index() { return index; }
    VTABLE_INDEX_SLOT(0) VTABLE_INDEX_SLOT(1) VTABLE_INDEX_SLOT(2) VTABLE_INDEX_SLOT(3) VTABLE_INDEX_SLOT(4)
    VTABLE_INDEX_SLOT(5) VTABLE_INDEX_SLOT(6) VTABLE_INDEX_SLOT(7) VTABLE_INDEX_SLOT(8) VTABLE_INDEX_SLOT(9)
    VTABLE_INDEX_SLOT(10) VTABLE_INDEX_SLOT(11) VTABLE_INDEX_SLOT(12) VTABLE_INDEX_SLOT(13) VTABLE_INDEX_SLOT(14)
    VTABLE_INDEX_SLOT(15) VTABLE_INDEX_SLOT(16) VTABLE_INDEX_SLOT(17) VTABLE_INDEX_SLOT(18) VTABLE_INDEX_SLOT(19)
    VTABLE_INDEX_SLOT(20) VTABLE_INDEX_SLOT(21) VTABLE_INDEX_SLOT(22) VTABLE_INDEX_SLOT(23) VTABLE_INDEX_SLOT(24)
    VTABLE_INDEX_SLOT(25) VTABLE_INDEX_SLOT(26) VTABLE_INDEX_SLOT(27) VTABLE_INDEX_SLOT(28) VTABLE_INDEX_SLOT(29)
    VTABLE_INDEX_SLOT(30) VTABLE_INDEX_SLOT(31) VTABLE_INDEX_SLOT(32) VTABLE_INDEX_SLOT(33) VTABLE_INDEX_SLOT(34)
    VTABLE_INDEX_SLOT(35) VTABLE_INDEX_SLOT(36) VTABLE_INDEX_SLOT(37) VTABLE_INDEX_SLOT(38) VTABLE_INDEX_SLOT(39)
    VTABLE_INDEX_SLOT(40) VTABLE_INDEX_SLOT(41) VTABLE_INDEX_SLOT(42) VTABLE_INDEX_SLOT(43) VTABLE_INDEX_SLOT(44)
    VTABLE_INDEX_SLOT(45) VTABLE_INDEX_SLOT(46) VTABLE_INDEX_SLOT(47) VTABLE_INDEX_SLOT(48) VTABLE_INDEX_SLOT(49)
    VTABLE_INDEX_SLOT(50) VTABLE_INDEX_SLOT(51) VTABLE_INDEX_SLOT(52) VTABLE_INDEX_SLOT(53) VTABLE_INDEX_SLOT(54)
    VTABLE_INDEX_SLOT(55) VTABLE_INDEX_SLOT(56) VTABLE_INDEX_SLOT(57) VTABLE_INDEX_SLOT(58) VTABLE_INDEX_SLOT(59)
    VTABLE_INDEX_SLOT(60) VTABLE_INDEX_SLOT(61) VTABLE_INDEX_SLOT(62) VTABLE_INDEX_SLOT(63) VTABLE_INDEX_SLOT(64)
#undef VTABLE_INDEX_SLOT
};

// src: RTTI. The object that lends its address to the index call.
class CDontUseThisGameSystem : public CAutoGameSystem {
};

// guess: names of the two templates and of the function below
template <typename EventMsg_t, void (IGameSystem::*pfnHandler)(const EventMsg_t&)>
struct GameSystemEventIndex {
    static int s_nIndex; // the vtable slot of the handler; -1 until the first use

    static int Get() {
        if (s_nIndex < 0) {
            s_nIndex = Calculate();
        }
        return s_nIndex;
    }

private:
    static int Calculate() {
        CDontUseThisGameSystem system;
        static IVTableIndexCalculator s_calculator;
        *reinterpret_cast<void**>(&system) = *reinterpret_cast<void**>(&s_calculator);
        return (system.*reinterpret_cast<int (IGameSystem::*)()>(pfnHandler))();
    }
};

template <typename EventMsg_t, void (IGameSystem::*pfnHandler)(const EventMsg_t&)>
int GameSystemEventIndex<EventMsg_t, pfnHandler>::s_nIndex = -1;

template <typename Callback>
inline void ForEachListenerOfEvent(const CUtlVector<CUtlVector<IGameSystem*>>& listenersOfEvents, int nEventIndex, Callback callback) {
    if (listenersOfEvents.Count() > nEventIndex) {
        const CUtlVector<IGameSystem*>& listeners = listenersOfEvents[nEventIndex];
        const int nListeners = listeners.Count();
        for (int i = 0; i < nListeners; ++i) {
            callback(listeners[i]);
        }
    }
}

template <typename Callback>
inline void ForEachGameSystemListener(int nEventIndex, Callback callback) {
    if (g_pGameSystemEventDispatcher) {
        ForEachListenerOfEvent(g_GameSystemListeners, nEventIndex, callback);
    }
}

template <typename Callback>
inline void ForEachOutOfGameSystemListener(int nEventIndex, Callback callback) {
    if (!g_pGameSystemEventDispatcher) {
        ForEachListenerOfEvent(g_OutOfGameSystemListeners, nEventIndex, callback);
    }
}

template <typename EventMsg_t, void (IGameSystem::*pfnHandler)(const EventMsg_t&)>
inline void DispatchGameSystemEvent(const EventMsg_t& msg) {
    ForEachGameSystemListener(GameSystemEventIndex<EventMsg_t, pfnHandler>::Get(),
                              [&msg](IGameSystem* pSystem) { (pSystem->*pfnHandler)(msg); });
}

// The same while no loop mode is active.
template <typename EventMsg_t, void (IGameSystem::*pfnHandler)(const EventMsg_t&)>
inline void DispatchOutOfGameSystemEvent(const EventMsg_t& msg) {
    ForEachOutOfGameSystemListener(GameSystemEventIndex<EventMsg_t, pfnHandler>::Get(),
                                   [&msg](IGameSystem* pSystem) { (pSystem->*pfnHandler)(msg); });
}
