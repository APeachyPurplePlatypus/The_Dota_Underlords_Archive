// Atexit destructor of a static object with two CUtlHashMapLarge and one CUtlVector (server.dll:0x1270110). It is read by the
// challenge condition parser (server.dll:0x190330, str "Failed to parse internal condition in challenge %s").
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast (/d2OptimizeMagicStatics- omitted: .text$yd is outside link_domains).
#include <stddef.h>
#include "../../include/source2/tier1/utlhashmaplarge.h"

// guess: class, member and object names; 12-byte hash nodes
struct ChallengeConditionMaps_t {
    CUtlHashMapLarge<int, int> m_mapFirst;   // +0x00
    CUtlHashMapLarge<int, int> m_mapSecond;  // +0x58
    CUtlVector<void*> m_vecConditions;       // +0xb0
};
static_assert(offsetof(ChallengeConditionMaps_t, m_mapSecond) == 0x58, "m_mapSecond");
static_assert(offsetof(ChallengeConditionMaps_t, m_vecConditions) == 0xb0, "m_vecConditions");

static ChallengeConditionMaps_t s_ChallengeConditionMaps; // src: server.dll:0x1270110, destructor server.dll:0xc3a1a0
