// src: RTTI + schema (work/schemas/server.dll.json: CDAC_Ability 0x538, CDAC_Item_ArcaneBoots 0x638,
//            CDAC_Item_Skadi 0x650, CDAC_Item_ShivasGuard 0x680);
//      disasm server.dll:0x224dd0, 0x28a180, 0x28ccf0 (52 B x3 scalar deleting dtors).
// Reconstructed Source 2 CDAC_Item_* scalar deleting destructors (Track B canonical rebind).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/dac_item_dtors.h"

// Emit vtables & compiler-synthesized scalar deleting destructors:
//   server.dll:0x224dd0 (52 B) ??_GCDAC_Item_ArcaneBoots@@UEAAPEAXI@Z
//   server.dll:0x28ccf0 (52 B) ??_GCDAC_Item_Skadi@@UEAAPEAXI@Z
//   server.dll:0x28a180 (52 B) ??_GCDAC_Item_ShivasGuard@@UEAAPEAXI@Z
CDAC_Item_ArcaneBoots::CDAC_Item_ArcaneBoots() = default;
CDAC_Item_Skadi::CDAC_Item_Skadi() = default;
CDAC_Item_ShivasGuard::CDAC_Item_ShivasGuard() = default;
