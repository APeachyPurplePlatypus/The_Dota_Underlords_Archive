// src: RTTI .?AVCSource2Client@@ (vtable client.dll:0xe82b28, slot 57);
//      IGameSystem::ClientFullySignedOn (slot 9, thunk client.dll:0x298234);
//      Source SDK SIGNONSTATE_FULL == 6.
#include "source2/client_entities.h"
#include "source2/gamesystem_events.h"

struct EventClientFullySignedOn_t {};

// client.dll:0x81d4f0 (254 B)
void CSource2Client::NotifyClientSignon(int nState) {
    if (nState == 6) {
        EventClientFullySignedOn_t msg;
        DispatchGameSystemEvent<EventClientFullySignedOn_t, &IGameSystem::ClientFullySignedOn>(msg);
    }
}
