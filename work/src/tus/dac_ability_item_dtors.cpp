// src: RTTI + schema (4x CDAC_Ability_* / CDAC_Item_* 52 B scalar deleting dtors:
//            server.dll:0x1824b0, 0x18c8e0, 0x254280, 0x260860; 208 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_ability_item_dtors.h"

CDAC_Ability_Puck_IllusoryOrb::CDAC_Ability_Puck_IllusoryOrb() = default;
CDAC_Ability_Viper_3star::CDAC_Ability_Viper_3star() = default;
CDAC_Item_BloodboundHat::CDAC_Item_BloodboundHat() = default;
CDAC_Item_ForceStaff::CDAC_Item_ForceStaff() = default;
