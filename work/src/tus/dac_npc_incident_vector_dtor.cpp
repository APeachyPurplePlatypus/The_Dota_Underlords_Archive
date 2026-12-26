// src: RTTI "CUtlVectorFixedGrowable<CDAC_NPC_Incident, 1024>" (server.dll:0x121abb0); the caller server.dll:0x2cb920 destroys a
//      CDAC_NPC_History (vtable server.dll:0xdb87d8), whose schema field m_vecIncidents is at +0x08
#include "source2/server_dac_npc_incident.h"

// server.dll:0x2d8c50 (207 B): the destructor of its base, which the vector's own destructor becomes
template class CUtlVectorFixedGrowable<CDAC_NPC_Incident, 1024>;
