#define GAME_DLL
#include "include/gm1_dac_spirit_brother.h"
#include "source2/server_dac_modifier_meepo_poof.h"
#include "source2/server_dac_combat_gesture.h"

// src: RTTI CDAC_Modifier_Assassin_QueenOfPain
class CDAC_Modifier_Assassin_QueenOfPain : public CDAC_Modifier_Assassin_SimpleVanish {
public:
    void OnCreated(KeyValues* pKV) override;
};

// src: guess - initialize vanish, apply its duration and record the caster's blink gesture.
void CDAC_Modifier_Assassin_QueenOfPain::OnCreated(KeyValues* pKV)
{
    DACMeepoPoofDetail::BaseVanishOnCreated(this, pKV);
    SetDuration(GetVanishDuration(), true);
    RecordStartGesture(DACJullHappyHourDetail::LookupModifierDACNPC(m_hCaster),
                       0x605, 0.0f, 0.2f, 8, 0.0f);
}
