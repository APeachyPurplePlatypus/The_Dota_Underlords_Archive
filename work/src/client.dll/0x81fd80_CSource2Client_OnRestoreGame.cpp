// src: RTTI .?AVCSource2Client@@ (vtable client.dll:0xe82b28, slot 131);
//      IGameSystem slot 32 (thunk client.dll:0x2983b8, twin server.dll:0x84abd0).
//      guess: name - OnRestoreGame (dispatches IGameSystem slot 32 event).
#include "source2/client_entities.h"
#include "source2/gamesystem_events.h"

struct EventRestoreGame_t {
    void* m_pSaveRestore; // +0x00 guess: name
};

static int GetRestoreGameEventIndex() {
    static int s_nIndex = -1;
    if (s_nIndex < 0) {
        CDontUseThisGameSystem system;
        static IVTableIndexCalculator s_calculator;
        *reinterpret_cast<void**>(&system) = *reinterpret_cast<void**>(&s_calculator);
        s_nIndex = (system.*reinterpret_cast<int (IGameSystem::*)()>(&IGameSystem::v32))();
    }
    return s_nIndex;
}

// client.dll:0x81fd80 (254 B, 5 chunks)
void CSource2Client::OnRestoreGame(void* pRestore) {
    EventRestoreGame_t msg = { pRestore };
    auto pfn = reinterpret_cast<void (IGameSystem::*)(const EventRestoreGame_t&)>(&IGameSystem::v32);
    ForEachGameSystemListener(GetRestoreGameEventIndex(),
                              [&msg, pfn](IGameSystem* pSystem) { (pSystem->*pfn)(msg); });
}
