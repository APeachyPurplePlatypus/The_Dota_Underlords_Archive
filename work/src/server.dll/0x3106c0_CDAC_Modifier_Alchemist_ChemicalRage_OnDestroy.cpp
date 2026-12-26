#define GAME_DLL
#include "include/gm1_dac_entity_lookup.h"
#include "source2/server_dac_combat_gesture.h"

// src: RTTI CDAC_Modifier_Alchemist_ChemicalRage
class CDAC_Modifier_Alchemist_ChemicalRage : public CDAC_Modifier {
public:
    void OnDestroy() override;
};

// src: guess - server.dll:0x3106c0, slot 71 records the caster's gesture when Chemical Rage ends.
void CDAC_Modifier_Alchemist_ChemicalRage::OnDestroy()
{
    RecordStartGesture(GetModifierCaster(this), 0x62c, 0.1f, 0.1f, 9, 0.0f);
}
