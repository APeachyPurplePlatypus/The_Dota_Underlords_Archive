// src: RTTI CDAC_Modifier_Crystal_Maiden_3star_Aura (base CDAC_Modifier; server.dll:0x1722c0, 256 B)
// Recipe: game area, --toolset 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include /Iwork/src/server.dll /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_gamerules_w20.h"
#include "../../include/source2/server_gamemodes.h"

class CDAC_Modifier_Crystal_Maiden_3star_Aura : public CDAC_Modifier {
public:
    int GetAuraRadius() override; // src: guess - returns 8 (board range) when 3-star passive enabled, else -1
};

int CDAC_Modifier_Crystal_Maiden_3star_Aura::GetAuraRadius()
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return -1;
    if (!g_pDACGameRules->m_pGameMode->AreThreeStarAbilitiesEnabled())
        return -1;
    if (GetModifierCaster(this)->m_nRank == 3)
        return 8;
    return -1;
}
