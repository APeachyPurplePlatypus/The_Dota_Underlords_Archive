// src: RTTI .?AVCEconItemDescription@@ (client.dll:0xeba2a0, slot 3); public TF2 econ_item_description.cpp.
//   CEconItemDescription::AddDescLine (client.dll:0x8f1b40, 402 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/econ_item_description.h"

// client.dll:0x8f1b40 (402 B)
void CEconItemDescription::AddDescLine(const char* pString, attrib_colors_t eColor, uint32_t unMetaType,
                                       CUtlVector<econ_item_description_line_t>* pvecDescLines, uint32_t unDefIndex) {
    if ((unMetaType & (kDescLineFlag_Name | kDescLineFlag_Type | kDescLineFlag_Desc)) == 0) {
        m_unLineCount++;
    }

    if (!pvecDescLines) {
        pvecDescLines = &m_vecDescLines;
    }

    econ_item_description_line_t& line = (*pvecDescLines)[pvecDescLines->AddToTail()];
    line.eColor = eColor;
    line.unMetaType = unMetaType;
    line.sText = pString;
    line.unDefIndex = unDefIndex;
}
