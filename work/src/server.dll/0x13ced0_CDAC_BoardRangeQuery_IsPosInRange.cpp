// src: guess - checks whether a world position is within Chebyshev board range of modifier origin
//   server.dll @ 0x13ced0 (477 B, 3 chunks, e8=0)
#include <stdint.h>
#include <stdlib.h>
#include "include/h4_dac_board_cell.h"

struct RangeModifier_t {
    uint8_t m_Base[0x840];
    int32_t m_nRange;   // +0x840
    Vector m_vOrigin;   // +0x844
};

class CDAC_BoardRangeQuery {
public:
    uint8_t m_Fields[0x580];
    RangeModifier_t* m_pModifier;  // +0x580

    bool IsPosInRange(const Vector& pos) const;
};

bool CDAC_BoardRangeQuery::IsPosInRange(const Vector& pos) const {
    RangeModifier_t* pMod = m_pModifier;
    if (!pMod) {
        return false;
    }
    DACBoardCell_t a = WorldToBoardCell(pos);
    DACBoardCell_t b = WorldToBoardCell(pMod->m_vOrigin);
    return abs(a.m_nRow - b.m_nRow) <= pMod->m_nRange &&
           abs(a.m_nColumn - b.m_nColumn) <= pMod->m_nRange;
}