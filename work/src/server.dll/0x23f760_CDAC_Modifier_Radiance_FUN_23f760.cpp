// src: RTTI CDAC_Modifier_Radiance
#include "../../cal/w23_handle/handle_get.h"
bool FUN_2b1cd0(CDAC_Unit* pUnit); // callee 0x2b1cd0, unit in rcx
class CDAC_Modifier_Radiance : public CDAC_Modifier {
public:
    int FUN_23f760();
};
int CDAC_Modifier_Radiance::FUN_23f760()
{
    CDAC_Unit* pParent = CBaseEntity::ToUnit(m_hParent.Get());
    return !FUN_2b1cd0(pParent);
}
