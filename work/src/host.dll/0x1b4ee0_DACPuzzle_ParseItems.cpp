// src: host.dll:0x1b4ee0..0x1b50ac (DACPuzzle_ParseItems, 460 B);
//      str "Unknown item '%s' specified when loading puzzle\n" @ host.dll:0x33b5b0.
#include "source2/dac_puzzle_setup.h"

DACPuzzleBoardSetup* DACPuzzle_ParseItems(KeyValues3* pKV) {
    void* pMem = g_pMemAlloc->Alloc(sizeof(DACPuzzleBoardSetup));
    DACPuzzleBoardSetup* pSetup = pMem ? new (pMem) DACPuzzleBoardSetup : nullptr;
    KeyValues3::ArrayIter it = pKV->GetArrayIter();
    for (KeyValues3* pElem; it.GetCurrent(pElem); it.Advance()) {
        void* pItem = g_pDACGameDefsLookup->FindItemByName(pElem->GetStringWithDefault(""));
        if (!pItem) {
            if (LoggingSystem_IsChannelEnabled(g_nDACPuzzleLogChannel, static_cast<LoggingSeverity_t>(2))) {
                LoggingSystem_Log(g_nDACPuzzleLogChannel, static_cast<LoggingSeverity_t>(2),
                                  "Unknown item '%s' specified when loading puzzle\n", pElem->GetStringWithDefault(""));
            }
        } else {
            pSetup->m_vecItems.AddToTail(pItem);
        }
    }
    return pSetup;
}
