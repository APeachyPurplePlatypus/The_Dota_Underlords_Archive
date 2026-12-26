// src: RTTI (.?AVCDACItemSystem@@);
//      disasm server.dll:0x9c0aa0 / client.dll:0x919070 (301 B, 7 ch x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/dac_item_system_g12.h"

static inline int FindDACItemSystemListener(const CUtlVector<void*>& vec, void* pListener) {
    for (int i = 0; i < vec.Count(); ++i) {
        if (vec[i] == pListener) {
            return i;
        }
    }
    return -1;
}

void CDACItemSystem::RegisterListener(void* pListener) { // src: server.dll:0x9c0aa0, client.dll:0x919070 (301 B, 7 ch x2)
    if (FindDACItemSystemListener(g_vecDACItemSystemListeners, pListener) == -1) {
        g_vecDACItemSystemListeners.AddToTail(pListener);
    }
}
