// src: RTTI CDAC_Modifier_Medusa_Hunter_Bonus
// server.dll RVA 0x14cbf0 (69 bytes) — CDAC_Modifier_Medusa_Hunter_Bonus::OnCreated(CDACUnit*)

class CDACUnit;

// 0xbe0a50 (unattributed): int CDAC_GetIntKeyValue(CDACUnit*, const char* key, int def)
extern int CDAC_GetIntKeyValue(CDACUnit* pUnit, const char* pKey, int nDefault);

class CDAC_Modifier_Medusa_Hunter_Bonus {
public:
    void* m_pVftable;                     // 0x000  (base region 0x008..0x7FF untouched here)
    alignas(2048) unsigned int m_nUnk800; // 0x800
    unsigned int m_nUnk804;               // 0x804
    alignas(64) unsigned int m_nUnk840;   // 0x840
    bool m_bUnk844;                       // 0x844
    unsigned int m_nUnk848;               // 0x848
    unsigned int m_nUnk84C;               // 0x84C
    unsigned int m_nUnk850;               // 0x850
    unsigned int m_nUnk854;               // 0x854
    int m_nAttackBonusPctPerLevel;        // 0x858  // src: str "attack_bonus_pct_per_level"

    void OnCreated(CDACUnit* pOwner);
};

void CDAC_Modifier_Medusa_Hunter_Bonus::OnCreated(CDACUnit* pOwner)
{
    m_nAttackBonusPctPerLevel = CDAC_GetIntKeyValue(pOwner, "attack_bonus_pct_per_level", 0);
    m_nUnk840 = 18;
    m_bUnk844 = true;
    m_nUnk848 = 18;
}
