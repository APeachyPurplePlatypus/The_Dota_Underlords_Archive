#pragma once
// src: public Source 2 SDK playerslot.h CSplitScreenSlot (moved out of convar.h, so that igameeventsystem.h does not need the console variables)

struct CSplitScreenSlot {
    CSplitScreenSlot(int nSlot) : m_Data(nSlot) {}
    int m_Data;
};
