#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"
#include "source2/server_dac_modifier_forcestaff_push.h"

// src: RTTI CDAC_Modifier_ForceStaff_Push_Old
class CDAC_Modifier_ForceStaff_Push_Old : public DACForceStaffDetail::CDACModifierLeapBase {
public:
    void OnCreated(KeyValues* pKV) override;
};

// src: guess - server.dll:0x24f170 records the pushed unit's gesture before starting the leap.
void CDAC_Modifier_ForceStaff_Push_Old::OnCreated(KeyValues* pKV)
{
    RecordStartGesture(GetModifierParent(this), 0x5e4, 0.2f, 0.2f, 8, 0.0f);
    OnLeapBaseCreated(pKV);
}
