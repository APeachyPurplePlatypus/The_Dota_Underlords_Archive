// src: RTTI CDAC_Modifier_Slark_EssenceShift
// server.dll RVA 0x0d1d80 (82 B) - MSVC 14.29 /O2 /GS- /EHs-c- /Gy /Gd /MT /GR
// Callees: 0xbe0910 KeyValues::GetFloat, 0xbe0a50 KeyValues::GetInt
// Strings: "stolen_aspd" @ 0xd21270, "stolen_dmg" @ 0xd21280 (src: str)

class KeyValues
{
public:
    float GetFloat(const char* pKeyName, float flDefault); // -> 0xbe0910
    int   GetInt(const char* pKeyName, int nDefault);      // -> 0xbe0a50
};

// src: RTTI CDAC_Modifier (base chain, 0x840 bytes before derived fields)
class CDAC_Modifier
{
public:
    void* m_pVTable;                 // 0x000
    float m_flDuration;              // 0x008
    int   m_nStackCount;             // 0x00C
    float m_flModifierValues[128];   // 0x010
    int   m_nModifierState;          // 0x210
    float m_flPerStackValues[64];    // 0x214
    int   m_nCasterHandle;           // 0x314
    float m_flAttributeBonuses[256]; // 0x318
    int   m_nTargetHandle;           // 0x718
    float m_flStatMultipliers[48];   // 0x71C
    int   m_nAbilityHandle;          // 0x7DC
    float m_flAccumulatedStats[24];  // 0x7E0
};

// src: RTTI CDAC_Modifier_Slark_EssenceShift
class CDAC_Modifier_Slark_EssenceShift : public CDAC_Modifier
{
public:
    void LoadFromKeyValues(KeyValues* pKV);

    float m_flStolenAttackSpeed;     // 0x840
    int   m_nStolenDamage;           // 0x844
};

void CDAC_Modifier_Slark_EssenceShift::LoadFromKeyValues(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_flStolenAttackSpeed = pKV->GetFloat("stolen_aspd", 0.0f);
    m_nStolenDamage = pKV->GetInt("stolen_dmg", 0);
}
