// src: RTTI (.?AVCDAC_Ability_Enno_PoisonSpin@@ in server.dll:0x0cc3a0, 311 B)
//      schema CDAC_Ability::m_vCastPosition (+0x50c)
//      vec3_invalid (server.dll:0x1134bf0), Vector::operator== (server.dll:0x0a3960)
// Reuses dac_unit_search.h (WorldToBoardCell, DACBoardCell_t, vec3_invalid, operator==).

#include "dac_unit_search.h"

struct DACBoardCellEntry_t {
    uint8_t m_Opaque00[0x09]; // +0x00..+0x09 // RULE-EXCEPTION: filler-member, opaque board cell state prefix before flag (+0x09)
    bool m_bBlocked;          // +0x09 (guess name)
};

struct DACBoardCellGrid_t {
    DACBoardCellEntry_t* m_Cells[8][8];

    DACBoardCellEntry_t* GetCell(const DACBoardCell_t& cell) const {
        if (static_cast<uint32_t>(cell.m_nColumn) > 7u || static_cast<uint32_t>(cell.m_nRow) > 7u) {
            return nullptr;
        }
        return m_Cells[cell.m_nRow][cell.m_nColumn];
    }
};

extern DACBoardCellGrid_t g_BoardCellGrid; // src: server.dll:0x12751e8

class CDAC_Ability_Enno_PoisonSpin : public CBaseEntity {
public:
    uint8_t m_Opaque440[0xcc]; // +0x440..+0x50c // RULE-EXCEPTION: filler-member, opaque CDAC_Ability prefix before m_vCastPosition (+0x50c)
    Vector m_vCastPosition;    // +0x50c

    virtual bool HasValidCastPosition(); // src: server.dll:0x0cc3a0 (guess name: slot 221)
};
static_assert(offsetof(CDAC_Ability_Enno_PoisonSpin, m_vCastPosition) == 0x50c, "m_vCastPosition");

// server.dll:0x0cc3a0 (311 B)
bool CDAC_Ability_Enno_PoisonSpin::HasValidCastPosition() {
    Vector vecPos = m_vCastPosition;
    if (vecPos == vec3_invalid) {
        return false;
    }
    DACBoardCell_t cell = WorldToBoardCell(vecPos);
    DACBoardCellEntry_t* pCell = g_BoardCellGrid.GetCell(cell);
    if (!pCell) {
        return false;
    }
    return !pCell->m_bBlocked;
}
