// src: RTTI .?AVCMsgPlayerCombatResult_DamageSource@@ (vtable server.dll:0xe83348);
//      server.dll:0x22df80 (CUtlVector<CMsgPlayerCombatResult_DamageSource>::operator=, 340 B, 4 chunks);
//      calls out-of-line SetCountNonDestructively (server.dll:0x22eb10).
#include "source2/tier1/utlvector.h"
#include "dac_gamemessages.pb.h"

extern template void CUtlVector<CMsgPlayerCombatResult_DamageSource>::SetCountNonDestructively(int);
template CUtlVector<CMsgPlayerCombatResult_DamageSource>&
CUtlVector<CMsgPlayerCombatResult_DamageSource>::operator=(const CUtlVector<CMsgPlayerCombatResult_DamageSource>&);
