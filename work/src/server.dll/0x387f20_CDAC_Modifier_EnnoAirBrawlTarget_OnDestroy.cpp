// src: RTTI CDAC_Modifier_EnnoAirBrawlTarget (vtable slot 71 = 0x387f20, 365 B);
//      combat event StopGesture activity 0x5e4 (ACT_DOTA_FLAIL), then snap unit to board cell (FUN_2bac80).
#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"

// src: server.dll:0x2bac80 (declared in include/nc1_dac_npc_callees.h); snaps unit to board cell center.
void FUN_2bac80(CDAC_NPC* pUnit);

class CDAC_Modifier_EnnoAirBrawlTarget : public CDAC_Modifier {
public:
    void OnDestroy() override; // slot 71, server.dll:0x387f20
};

void CDAC_Modifier_EnnoAirBrawlTarget::OnDestroy()
{
    RecordStopGesture(GetModifierParent(this), 0x5e4);
    FUN_2bac80(GetModifierParent(this));
}
