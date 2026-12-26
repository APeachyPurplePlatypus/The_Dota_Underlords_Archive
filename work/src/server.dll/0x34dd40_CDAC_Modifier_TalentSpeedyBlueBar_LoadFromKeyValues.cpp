// src: RTTI CDAC_Modifier_Hobgen_KeepItSecret / str "silence_duration"
// src: RTTI CDAC_Modifier_Hobgen_MeltingPoint / str "armor_loss_per_second"
// src: RTTI CDAC_Modifier_TalentSpeedyBlueBar / str "mana_regen"
#include <cstdint>
class KeyValues {
public:
    float GetFloat(const char* pKeyName, float flDefault);
};
class CDAC_Modifier {
public:
    virtual ~CDAC_Modifier();
    char m_Base0[0x88];
    uint64_t m_nField90;
    char m_Base1[0x840 - 0x98];
};
class CDAC_Modifier_Hobgen_KeepItSecret : public CDAC_Modifier {
public:
    void LoadFromKeyValues(KeyValues* pKV);
    bool m_bSilenced;          // 0x840
    float m_flSilenceDuration; // 0x844
};
void CDAC_Modifier_Hobgen_KeepItSecret::LoadFromKeyValues(KeyValues* pKV)
{
    m_nField90 = 0;
    m_bSilenced = false;
    m_flSilenceDuration = pKV->GetFloat("silence_duration", 0.0f);
}
class CDAC_Modifier_Hobgen_MeltingPoint : public CDAC_Modifier {
public:
    void LoadFromKeyValues(KeyValues* pKV);
    float m_flArmorLossPerSecond; // 0x840
    int m_nArmorLost;             // 0x844
};
void CDAC_Modifier_Hobgen_MeltingPoint::LoadFromKeyValues(KeyValues* pKV)
{
    m_flArmorLossPerSecond = pKV->GetFloat("armor_loss_per_second", 0.0f);
    m_nArmorLost = 0;
    m_nField90 = 0x3f800000;
}
class CDAC_Modifier_TalentSpeedyBlueBar : public CDAC_Modifier {
public:
    void LoadFromKeyValues(KeyValues* pKV);
    int m_nManaRegen; // 0x840
};
void CDAC_Modifier_TalentSpeedyBlueBar::LoadFromKeyValues(KeyValues* pKV)
{
    m_nManaRegen = (int)pKV->GetFloat("mana_regen", 0.0f);
}
