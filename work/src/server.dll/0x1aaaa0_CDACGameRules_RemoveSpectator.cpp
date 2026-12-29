// src: server.dll:0x1aaaa0 (545 B, 9 chained chunks); called by 0x1d2d80 @ 0x1d2e26.
#include "source2/server_dac_gamerules_w20.h"

void CDACGameRules::RemoveSpectator(uint32_t unAccountID) {
    int iFound = m_vecSpectatorAccountIDs.Find(unAccountID);
    if (iFound == -1)
        return;

    m_vecSpectatorAccountIDs.FastRemove(iFound);

    int iSlot = m_mapAccountIDToSpectatorSlot.FindKey(unAccountID);
    if (iSlot != m_mapAccountIDToSpectatorSlot.InvalidIndex()) {
        PlayerSlot_t slot = m_mapAccountIDToSpectatorSlot[iSlot];
        SetSpectatorTarget(slot, PlayerSlot_t{ 0 });
        m_vecFreeSpectatorSlots.AddToTail(slot);
        m_mapAccountIDToSpectatorSlot.RemoveAt(iSlot);
    }
}
