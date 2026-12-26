// game/shared/dac/dac_shareddefs.cpp, continued: CDACPlayerItemSlots empty-slot allocator.
// src: guess - CDACPlayerItemSlots_FindOrAddEmptySlot (server.dll:0x326240, 363 B, 5 chunks);
//      returns the index of the first empty item slot, or marks linked parent players dirty and appends a new empty slot.
#include "0x3256f0_dac_shareddefs_PlayerComponents.cpp"

int CDACPlayerItemSlots_FindOrAddEmptySlot(CDACPlayerItemSlots* pSlots)
{
    for (int i = 0; i < pSlots->m_vecItemSlots.Count(); ++i) {
        if (pSlots->m_vecItemSlots[i].m_pItemDef == nullptr)
            return i;
    }

    pSlots->GetParentPlayers();
    return pSlots->m_vecItemSlots.AddToTail(DACItemSlot{});
}
