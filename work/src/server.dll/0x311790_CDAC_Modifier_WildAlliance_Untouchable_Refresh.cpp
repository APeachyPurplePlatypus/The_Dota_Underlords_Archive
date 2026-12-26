// src: RTTI CDAC_Modifier_WildAlliance_Untouchable; keys src: str "slow", "chance"
// guess: method name; re-reads the keys and keeps the larger of old/new values.
#include "include/CDAC_Modifier.h"

class CDAC_Modifier_WildAlliance_Untouchable : public CDAC_Modifier {
public:
    void Refresh(KeyValues* pKV);

    int m_nSlow;   // +0x840 "slow"
    int m_nChance; // +0x844 "chance"
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_Untouchable, m_nSlow) == 0x840, "layout");

void CDAC_Modifier_WildAlliance_Untouchable::Refresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    int nOldSlow = m_nSlow;
    int nOldChance = m_nChance;
    m_nSlow = pKV->GetInt("slow", 0);
    m_nChance = pKV->GetInt("chance", 0);
    if (nOldSlow > m_nSlow)
        m_nSlow = nOldSlow;
    if (nOldChance > m_nChance)
        m_nChance = nOldChance;
}
