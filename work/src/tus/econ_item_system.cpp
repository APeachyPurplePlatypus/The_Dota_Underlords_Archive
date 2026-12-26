// src: server.dll:0x9c0bd0 / client.dll:0x9191a0 (CEconItemSystem::RemoveListener, 120 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/econ_item_system.h"

void CEconItemSystem::RemoveListener(void* pListener) {
    int idx = -1;
    for (int i = 0; i < s_Listeners.m_Size; ++i) {
        if (s_Listeners.m_Memory.m_pMemory[i] == pListener) {
            idx = i;
            break;
        }
    }
    if (idx != -1) {
        int numToMove = s_Listeners.m_Size - idx - 1;
        if (numToMove > 0) {
            memmove(&s_Listeners.m_Memory.m_pMemory[idx],
                    &s_Listeners.m_Memory.m_pMemory[idx + 1],
                    static_cast<size_t>(numToMove) * sizeof(void*));
        }
        --s_Listeners.m_Size;
    }
}
