// src: disasm (server.dll:0x205040..0x205195, 341 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<DuosCombatAssignment_t>::InsertMultipleBefore(int, int)
//      called by CDAC_GM_Duos::FindCombatAssignmentsMatchingCriteria (server.dll:0x1d9380).

#include <stdint.h>

#include "source2/tier1/utlvector.h"

// src: guess - 0x20-byte combat assignment entry in CDAC_GM_Duos::FindCombatAssignmentsMatchingCriteria
struct DuosCombatAssignment_t {
    uint8_t m_nTeamIndex = 0;      // +0x00
    uint32_t m_nMatchCount = 0;    // +0x04
    uint8_t m_nOpponentIndex = 0;  // +0x08
    uint32_t m_nPriority;          // +0x0c
    uint8_t m_nState = 0;          // +0x10
    uint64_t m_nPairingMask = 0;   // +0x18
};
static_assert(sizeof(DuosCombatAssignment_t) == 0x20, "DuosCombatAssignment_t size");

template int CUtlVector<DuosCombatAssignment_t>::InsertMultipleBefore(int, int);
