// src: RTTI CDAC_Modifier_WildAlliance_Inspire; keys src: str "radius", "armor", "hp_regen"
// guess: method name; re-reads the keys and keeps the larger of old/new values.
#include "include/CDAC_Modifier.h"

class CDAC_Modifier_WildAlliance_Inspire : public CDAC_Modifier {
public:
    void Refresh(KeyValues* pKV);

    int m_nRadius;  // +0x840 "radius"
    int m_nArmor;   // +0x844 "armor"
    int m_nHPRegen; // +0x848 "hp_regen"
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_Inspire, m_nRadius) == 0x840, "layout");

void CDAC_Modifier_WildAlliance_Inspire::Refresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    int nOldRadius = m_nRadius;
    int nOldArmor = m_nArmor;
    int nOldHPRegen = m_nHPRegen;
    m_nRadius = pKV->GetInt("radius", 0);
    m_nArmor = pKV->GetInt("armor", 0);
    m_nHPRegen = pKV->GetInt("hp_regen", 0);
    if (nOldRadius > m_nRadius)
        m_nRadius = nOldRadius;
    if (nOldArmor > m_nArmor)
        m_nArmor = nOldArmor;
    if (nOldHPRegen > m_nHPRegen)
        m_nHPRegen = nOldHPRegen;
}
