// src: server.dll:0x1fab20 (202 B, 5 CHAININFO chunks) — out-of-line
//      CUtlVector<CMsgPlayerCombatResult_DamageSource>::GrowVector(int), called by
//      server.dll:0x22eb10 (SetCountNonDestructively). Element size 0x28 (40 B) from the
//      UtlMemory_CalcNewAllocationCount call (r9d=0x28); callees 0xbdc690
//      (UtlMemory_CalcNewAllocationCount) and 0xbdc610 (UtlMemory_Realloc).
#include "source2/tier1/utlvector.h"
#include "dac_gamemessages.pb.h"

extern template void CUtlVector<CMsgPlayerCombatResult_DamageSource>::GrowVector(int);
template void CUtlVector<CMsgPlayerCombatResult_DamageSource>::GrowVector(int);
