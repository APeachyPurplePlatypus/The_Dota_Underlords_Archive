// The scalar deleting destructors of eight abilities (52 B each). Each calls the destructor of its own class, a function of the module at the address given in the header.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_dac_ability_projectile_classes.h"

CDAC_Ability_Luna_MoonGlaive::CDAC_Ability_Luna_MoonGlaive() = default; // deleting destructor: server.dll:0xfb8f0
CDAC_Ability_DragonKnight_BreatheFire::CDAC_Ability_DragonKnight_BreatheFire() = default; // deleting destructor: server.dll:0x180f70
CDAC_Ability_Morphling_Waveform::CDAC_Ability_Morphling_Waveform() = default; // deleting destructor: server.dll:0x1811a0
CDAC_MangoTree_MangoThrow::CDAC_MangoTree_MangoThrow() = default; // deleting destructor: server.dll:0x181640
CDAC_Ability_Spectre_3star::CDAC_Ability_Spectre_3star() = default; // deleting destructor: server.dll:0x182050
CDAC_Ability_Wisp_Tether::CDAC_Ability_Wisp_Tether() = default; // deleting destructor: server.dll:0x189880
CDAC_Ability_Storm_Spirit_Ball_Lightning::CDAC_Ability_Storm_Spirit_Ball_Lightning() = default; // deleting destructor: server.dll:0x18a380
CDAC_Ability_Windrunner_Shackleshot::CDAC_Ability_Windrunner_Shackleshot() = default; // deleting destructor: server.dll:0x18bfe0
