// src: RTTI (.?AVCSource2Server@@ slot 40 in server.dll);
//      g_pAnimationSystem (server.dll:0x12542a8, IAnimationSystem slots 67 & 69);
//      server.dll:0x84c3f0 (395 B).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/server_gameinterface.h"
#include "source2/interfaces/ianimationsystem.h"
#include "source2/tier1/utlstring.h"

static inline AnimEventId_t EventList_HighestIndex() {
    if (!g_pAnimationSystem)
        return AnimEventId_t(0);
    return g_pAnimationSystem->GetMaxAnimEventId();
}

static inline const char* EventList_NameForIndex(int i) {
    if (!g_pAnimationSystem)
        return nullptr;
    return g_pAnimationSystem->GetAnimEventName(i);
}

// server.dll:0x84c3f0 (395 B)
void CSource2Server::GetAnimEventList(CUtlVector<CUtlString>& outList) {
    AnimEventId_t nMax = EventList_HighestIndex();
    for (AnimEventId_t i(0); i <= nMax; ++i) {
        outList.AddToTail(CUtlString(EventList_NameForIndex(i.Get())));
    }
}
