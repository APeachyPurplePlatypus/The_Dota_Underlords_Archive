#pragma once
// src: public Source 2 SDK playerslot.h CPlayerSlot; server.dll:0x84f590 matches only with a class, not with a plain int. The slot
// counts from 0 and is one less than the entity index of the player.
class CPlayerSlot {
public:
    CPlayerSlot(int nSlot) : m_Data(nSlot) {}
    int Get() const { return m_Data; }

private:
    int m_Data;
};
static_assert(sizeof(CPlayerSlot) == 4, "CPlayerSlot size");
