// src: RTTI CBaseCombatCharacter (vtable slot 73 override, server.dll:0xeffbb0); the CBaseEntity slot-73 body
//      (server.dll:0xa2440) stores m_iTeamNum (schema CBaseEntity +0x23f)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// Source 1 CBaseCombatCharacter::ChangeTeam: leave per-team state first (slot 382), then the base class stores the
// team, a CBaseEntity network variable (include/w166_base_entity_netvars.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w166_base_entity_netvars.h"

// server.dll:0x7c2a50 (80 B)
void CBaseCombatCharacter::ChangeTeam(int iTeamNum) {
    CCSlot382();
    CBaseFlex::ChangeTeam(iTeamNum);
}
