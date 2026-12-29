// src: CUtlVector<CMsgGameModeState_Puzzle_ActiveRule>::AddToTail (host.dll:0x1bc470, 328 B, 3 chunks)
//      CUtlVector<CMsgGameModeState_Puzzle_ActiveRule>::InsertMultipleBefore (host.dll:0x1e39e0, 503 B, 6 chunks)
// Linked with /GL + prebuilt dac_gamemessages.pb.obj so CMsgGameModeState_Puzzle_ActiveRule::CMsgGameModeState_Puzzle_ActiveRule()
// inlines cleanly across the LTCG boundary.
#include <stdint.h>

#include "dac_gamemessages.pb.h"
#include "source2/tier1/utlvector.h"

template int CUtlVector<CMsgGameModeState_Puzzle_ActiveRule>::AddToTail();
template int CUtlVector<CMsgGameModeState_Puzzle_ActiveRule>::InsertMultipleBefore(int, int);
