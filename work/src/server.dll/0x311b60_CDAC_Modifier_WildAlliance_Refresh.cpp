// src: RTTI CDAC_Modifier_WildAlliance_Push, CDAC_Modifier_WildAlliance_Roar;
//      keys src: str "chance", "speed", "length", "attack_speed", "buff_duration"
// guess: method names; re-read the KV keys on refresh and keep the old value where the old one
//        is the stronger one (larger chance/length/attack_speed/duration, smaller speed).
#include "include/CDAC_Modifier.h"

class CDAC_Modifier_WildAlliance_Push : public CDAC_Modifier {
public:
    void Refresh(KeyValues* pKV);

    int m_nChance; // +0x840 "chance"
    int m_nSpeed;  // +0x844 "speed"
    int m_nLength; // +0x848 "length"
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_Push, m_nChance) == 0x840, "layout");

class CDAC_Modifier_WildAlliance_Roar : public CDAC_Modifier {
public:
    void Refresh(KeyValues* pKV);
    void FUN_313020(); // src: FUN_313020 (rebuilds the roar buff from the stored values)

    int m_nAttackSpeed;      // +0x840 "attack_speed"
    float m_flBuffDuration;  // +0x844 "buff_duration"
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_Roar, m_nAttackSpeed) == 0x840, "layout");

// server.dll:0x311b60
void CDAC_Modifier_WildAlliance_Push::Refresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    int nOldChance = m_nChance;
    int nOldSpeed = m_nSpeed;
    int nOldLength = m_nLength;
    m_nChance = pKV->GetInt("chance", 0);
    m_nSpeed = pKV->GetInt("speed", 0);
    m_nLength = pKV->GetInt("length", 0);
    if (nOldChance > m_nChance)
        m_nChance = nOldChance;
    if (nOldLength > m_nLength)
        m_nLength = nOldLength;
    if (nOldSpeed < m_nSpeed)
        m_nSpeed = nOldSpeed;
}

// server.dll:0x312f80
void CDAC_Modifier_WildAlliance_Roar::Refresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    int nOldAttackSpeed = m_nAttackSpeed;
    float flOldDuration = m_flBuffDuration;
    m_nAttackSpeed = pKV->GetInt("attack_speed", 0);
    m_flBuffDuration = pKV->GetFloat("buff_duration", 0.0f);
    if (nOldAttackSpeed > m_nAttackSpeed)
        m_nAttackSpeed = nOldAttackSpeed;
    if (flOldDuration > m_flBuffDuration)
        m_flBuffDuration = flOldDuration;
    FUN_313020();
}
