// src: RTTI (.?AVCDACGameRules@@ in server.dll, COL off=0x0);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDACGameRules methods (1 RVA / 109 B):
//   ClearBoardsAndMatchState (0x1ce9e0, 109 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_gamerules_w20.h"

// server.dll:0x1ce9e0 (109 B)
void CDACGameRules::ClearBoardsAndMatchState() {
    if (m_pMatchSubSystem) {
        m_pMatchSubSystem->Reset();
    }
    CDACPlayerSlotEntry** pSlot = m_vecPlayerSlots.m_Memory.m_pMemory;
    CDACPlayerSlotEntry** pEnd = pSlot + m_vecPlayerSlots.m_Size;
    for (; pSlot != pEnd; ++pSlot) {
        (*pSlot)->m_pBoardHandle = nullptr;
    }
    m_nActiveCombatId = -1;
    m_nActiveRoundId = -1;
}
