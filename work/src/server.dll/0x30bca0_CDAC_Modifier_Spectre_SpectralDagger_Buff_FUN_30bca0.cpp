// src: RTTI CDAC_Modifier_Spectre_SpectralDagger_Buff
#include "../../cal/w23_handle/handle_get.h"
class CDAC_Modifier_Spectre_SpectralDagger_Buff : public CDAC_Modifier {
public:
    char pad_840[8];
    void* m_pAbility;   // +0x848
    bool m_bFlag;       // +0x850
    void FUN_30bca0();
};
void CDAC_Modifier_Spectre_SpectralDagger_Buff::FUN_30bca0()
{
    m_bFlag = false;
    if (m_pAbility == nullptr)
        return;
    CDAC_Unit* pParent = CBaseEntity::ToUnit(m_hParent.Get());
    if (pParent->Virt_730(m_pAbility, 4))
        m_bFlag = true;
}
