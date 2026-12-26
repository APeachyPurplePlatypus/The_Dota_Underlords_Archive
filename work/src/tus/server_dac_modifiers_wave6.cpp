// src: server.dll DAC Modifiers Wave 6 (1 non-LTCG func = 168 B):
//      0x30b800 CDAC_Modifier_Spectre_SpectralDagger::OnIntervalThink (168 B, slot 67)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/protos/gen /Iwork/src/server.dll/include
#define GAME_DLL
#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"

class CDAC_Ability_Spectre_SpectralDagger : public CDAC_Ability {
public:
    virtual void OnSpectralDaggerEnd(bool bArg); // slot 271 (+0x878)
};

class CDAC_Modifier_Spectre_SpectralDagger : public CDAC_Modifier {
public:
    void OnIntervalThink() override; // src: server.dll:0x30b800 (168 B, slot 67)
};

void CDAC_Modifier_Spectre_SpectralDagger::OnIntervalThink()
{
    CDAC_Ability_Spectre_SpectralDagger* pAbility = dynamic_cast<CDAC_Ability_Spectre_SpectralDagger*>(LookupModifierAbility(this));
    if (pAbility) {
        pAbility->OnSpectralDaggerEnd(false);
    }
}
