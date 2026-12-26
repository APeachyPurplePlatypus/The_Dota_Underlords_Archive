// src: RTTI CDAC_Venomancer_PlagueWard, server.dll 0x11b8f0
#include "include/dac_board_grid.h"

class CDAC_Venomancer_PlagueWard : public CDAC_Ability {
public:
    Vector GetCastTargetPosition() override;
};

// src: guess - get the center of an open cell next to the caster.
Vector CDAC_Venomancer_PlagueWard::GetCastTargetPosition()
{
    DACCellSearchOptions_t options;
    const DACBoardCell_t* cell = g_DACBoardGrid.FindOpenCell(
        GetAbilityCaster(this)->m_pGameSceneNode->GetAbsOrigin(), 1, options);
    if (!cell)
        return vec3_invalid;

    const DACBoardCell_t target = *cell;
    return Vector(float(target.m_nColumn * 128 - 448), float(target.m_nRow * 128 - 448), 0.0f);
}
