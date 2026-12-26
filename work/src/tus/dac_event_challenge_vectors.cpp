// The vectors of the event challenge definitions: AddToTail and destructor.
//   CUtlVector<EventNoDupeListEntry_t>::AddToTail     server.dll:0x1f8eb0, client.dll:0x6af480 (361 B)
//   CUtlVector<EventChallengeGoal_t>::AddToTail       server.dll:0x1f9020, client.dll:0x6af5f0 (340 B)
//   CUtlVector<EventNoDupeListEntry_t>::~CUtlVector   server.dll:0x1f13f0, client.dll:0x1ca320 (309 B)
// src: callers and the keys they read. EventNoDupeListEntry_t: server.dll:0x1961dc, client.dll:0x68a7fc ("reward_id",
//      "roll_numbers"), vector at +8 of the list. EventChallengeGoal_t: server.dll:0x1910a4, client.dll:0x685e44 ("goal", "reward").
// flags: --profile valve --toolset 14.29.30148 -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_event_challenges.h"

template CUtlVector<EventNoDupeListEntry_t>::~CUtlVector();
template int CUtlVector<EventNoDupeListEntry_t>::AddToTail();
template int CUtlVector<EventChallengeGoal_t>::AddToTail();
