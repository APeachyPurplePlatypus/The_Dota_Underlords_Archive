// src: RTTI CDAC_Modifier_Hobgen_HotRod
#include "../../cal/w23_handle/handle_get.h"

class CDAC_Modifier_Hobgen_HotRod : public CDAC_Modifier {
public:
    int m_840;
    void OnCreated(KeyValues* pKV);
};
void CDAC_Modifier_Hobgen_HotRod::OnCreated(KeyValues* pKV)
{
    CDAC_Unit* pParent = CBaseEntity::ToUnit(m_hParent.Get());
    m_840 = pKV->GetInt("speed_per_level", 0) * pParent->m_iLevel;
}
