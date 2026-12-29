// src: RTTI (.?AVCSource2Server@@ vtable slot 39 at server.dll:0x84c280);
//      IAnimationSystem slots 37/38 via g_pAnimationSystem (server.dll:0x12542a8);
//      tier1 CUtlVector<CUtlString>::AddToTail (work/include/source2/tier1/utlvector.h, utlstring.h).
// guess: CSource2Server::GetAllActivities name (enumerates 0..GetHighestActivityIndex() activity names).

#include "source2/server_gameinterface.h"
#include "source2/interfaces/ianimationsystem.h"

static inline int ActivityList_HighestIndex() {
    if (!g_pAnimationSystem)
        return 0;
    return g_pAnimationSystem->GetHighestActivityIndex();
}

static inline const char* ActivityList_NameForIndex(int nActivity) {
    if (!g_pAnimationSystem)
        return nullptr;
    return g_pAnimationSystem->GetActivityName(nActivity);
}

void CSource2Server::GetAllActivities(CUtlVector<CUtlString>& vecActivities) {
    for (int i = 0; i <= ActivityList_HighestIndex(); ++i) {
        CUtlString strName(ActivityList_NameForIndex(i));
        vecActivities.AddToTail(strName);
    }
}
