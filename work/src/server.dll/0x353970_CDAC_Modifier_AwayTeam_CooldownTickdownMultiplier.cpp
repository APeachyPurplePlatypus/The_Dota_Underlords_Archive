// src: RTTI CDAC_Modifier_AwayTeam; str "cooldown_rate_multiplier" (OnCreated server.dll:0x353930)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x353960).
#include "include/dac_modifier_events.h"
#include "include/h4_dac_board_cell.h"

class CDAC_Modifier_AwayTeam : public CDAC_Modifier {
public:
    int32_t m_nCooldownRateMultiplier; // +0x840 str "cooldown_rate_multiplier"
    CModifierFunctionResult GetModifierCooldownTickdownMultiplier(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_AwayTeam, m_nCooldownRateMultiplier) == 0x840, "m_nCooldownRateMultiplier");

// src: schema enum modifierfunction MODIFIER_PROPERTY_COOLDOWN_TICKDOWN_MULTIPLIER (+0x7e8); registered by server.dll:0x353960
// server.dll:0x353970 (487 B): the multiplier applies while the unit stands on the other half of the board
CModifierFunctionResult CDAC_Modifier_AwayTeam::GetModifierCooldownTickdownMultiplier(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    int nRow = WorldToBoardCell(GetModifierParent(this)->m_pGameSceneNode->GetAbsOrigin()).m_nRow;
    if (GetModifierParent(this)->m_iTeamNum == 2) {
        if (nRow < 4)
            return 0.0f;
    } else if (nRow > 3) {
        return 0.0f;
    }
    return static_cast<float>(m_nCooldownRateMultiplier);
}
