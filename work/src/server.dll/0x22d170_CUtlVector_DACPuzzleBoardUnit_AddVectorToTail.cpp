// src: guess - CUtlVector<DACPuzzleBoardUnit_t>::AddVectorToTail (called from CDAC_GM_Puzzle::EvaluateActiveRules at server.dll:0x2139c0; 0x28-byte element stride from server.dll:0x213546..0x213888)
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/dac_definitions.h"
#include "../../include/source2/dac_shareddefs.h"
#include "../../include/source2/dac_unit_state.h"
#include "../../include/source2/tier1/utlvector.h"

// src: guess - server.dll:0x213546..0x213888 (CDAC_GM_Puzzle::InitializeForPuzzleDef reads all fields of this 0x28-byte entry)
struct DACPuzzleBoardUnit_t {
    const DACUnitDef* m_pUnitDef;  // +0x00
    uint8_t m_unRank;              // +0x08
    const DACItemDef* m_pItemDef;  // +0x10
    DACBoardPosition_t m_Position; // +0x18
    int32_t m_nUnderlordBuildId;   // +0x20
};
static_assert(sizeof(DACPuzzleBoardUnit_t) == 0x28, "DACPuzzleBoardUnit_t size");

template int CUtlVector<DACPuzzleBoardUnit_t>::AddVectorToTail(const CUtlVector<DACPuzzleBoardUnit_t>&);
