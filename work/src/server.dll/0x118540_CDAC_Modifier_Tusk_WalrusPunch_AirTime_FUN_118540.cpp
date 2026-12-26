// src: RTTI CDAC_Modifier_Tusk_WalrusPunch_AirTime
#include "../../cal/w23_handle/handle_get.h"
// callee 0x1b4380: member of the object held in global 0x12b5fc0 (this=rcx, unit=rdx, flag=r8b, name=r9, two zeroed stack args)
class CSoundEmitter {
public:
    int FUN_1b4380(CDAC_Unit* pUnit, bool bFlag, const char* pszSound, void* pUserData, bool bExtra);
};
extern CSoundEmitter* g_pSoundEmitter; // data 0x12b5fc0
class CDAC_Modifier_Tusk_WalrusPunch_AirTime : public CDAC_Modifier {
public:
    void FUN_118540();
};
void CDAC_Modifier_Tusk_WalrusPunch_AirTime::FUN_118540()
{
    CDAC_Unit* pParent = CBaseEntity::ToUnit(m_hParent.Get());
    g_pSoundEmitter->FUN_1b4380(pParent, true, "Hero_Tusk.WalrusPunch.Damage", nullptr, false);
}
