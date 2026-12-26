// src: RTTI .?AVCMsgPlayerCombatResult_DamageSource@@ (vtable server.dll:0xe83348);
//      server.dll:0x22eb10 (CUtlVector<CMsgPlayerCombatResult_DamageSource>::SetCountNonDestructively, 363 B, 3 chunks);
//      calls out-of-line GrowVector (server.dll:0x1fab20).
#include "source2/tier1/utlvector.h"
#include "dac_gamemessages.pb.h"

extern template void CUtlVector<CMsgPlayerCombatResult_DamageSource>::GrowVector(int);
template void CUtlVector<CMsgPlayerCombatResult_DamageSource>::SetCountNonDestructively(int);
