// src: RTTI (.?AVCDAC_Client_CombatIncident@@);
//      disasm client.dll:0x6416d0 (62 B, cat=game, legacy src=None Track B rebind).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/client_combat_incident.h"

CDAC_Client_CombatIncident::CDAC_Client_CombatIncident() = default;
