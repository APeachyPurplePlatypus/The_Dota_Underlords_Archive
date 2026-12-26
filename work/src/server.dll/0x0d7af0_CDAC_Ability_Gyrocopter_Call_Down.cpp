#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"

// src: RTTI CDAC_Ability_Gyrocopter_Call_Down
class CDAC_Ability_Gyrocopter_Call_Down : public CDAC_Ability {
public:
    void RecordCallDownGesture();
};

// src: guess - server.dll:0x0d7af0 records the caster's Call Down gesture for combat playback.
void CDAC_Ability_Gyrocopter_Call_Down::RecordCallDownGesture()
{
    RecordStartGesture(GetAbilityCaster(this), 0x5ef, 0.1f, 0.1f, 9, 0.0f);
}
