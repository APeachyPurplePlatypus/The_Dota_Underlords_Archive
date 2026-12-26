// src: RTTI CDAC_Modifier_Weaver_ManaBreak
// server.dll RVA 0x147ca0 (77 bytes) — reads modifier params from KeyValues.

class KeyValues
{
public:
    float GetFloat(const char *pFieldName, float flDefault); // -> 0xbe0910
    int   GetInt(const char *pFieldName, int nDefault);      // -> 0xbe0a50
};

class CDAC_Modifier_Weaver_ManaBreak
{
public:
    void *m_pVFTable;              // 0x000
    int   m_nModifierId;           // 0x008
    int   m_nStacks;               // 0x00C
    unsigned int m_hCaster;        // 0x010
    unsigned int m_hOwner;         // 0x014
    float m_flDuration;            // 0x018
    float m_flExpireTime;          // 0x01C
    int   m_nPriority;             // 0x020
    int   m_nFlags;                // 0x024
    float m_flThinkInterval;       // 0x028
    float m_flNextThinkTime;       // 0x02C
    float m_flModifierValues[512]; // 0x030
    int   m_nStateFlags;           // 0x830
    int   m_nThinkCount;           // 0x834
    float m_flLastThinkTime;       // 0x838
    int   m_nThinkPhase;           // 0x83C
    float m_flDamagePerBurn;       // 0x840
    int   m_nManaPerHit;           // 0x844

    void Init(KeyValues *pKV);
};

void CDAC_Modifier_Weaver_ManaBreak::Init(KeyValues *pKV)
{
    m_flDamagePerBurn = pKV->GetFloat("damage_per_burn", 0.0f);
    m_nManaPerHit     = pKV->GetInt("mana_per_hit", 0);
}
