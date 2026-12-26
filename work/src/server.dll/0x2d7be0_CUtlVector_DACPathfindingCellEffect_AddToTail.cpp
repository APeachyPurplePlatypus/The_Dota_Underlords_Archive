// src: server.dll:0x2d7be0 (CUtlVector<DACPathfindingCellEffect_t>::AddToTail, 283 B, 3 chunks);
//      called by CDAC_PathfindingCell::ApplyEffects (0x2cd673), walked by CDAC_PathfindingCell::HasEffectFor (0x2cd7c0).
//      Element starts with CountdownTimer (RTTI .?AVCountdownTimer@@, vtable server.dll:0xdbea98).
#define GAME_DLL
#include "source2/server_timers.h"
#include "source2/tier1/utlvector.h"

class CDAC_NPC;

// src: guess - 0x20-byte pathfinding cell effect entry constructed in 0x2d7be0 and filled in 0x2cd673..0x2cd717
struct DACPathfindingCellEffect_t {
    CountdownTimer m_Timer;  // +0x00
    int32_t m_nTeam;         // +0x10
    int32_t m_nKeyword;      // +0x14
    CDAC_NPC* m_pSource;     // +0x18
};
static_assert(sizeof(DACPathfindingCellEffect_t) == 0x20, "DACPathfindingCellEffect_t size");

template int CUtlVector<DACPathfindingCellEffect_t>::AddToTail();
