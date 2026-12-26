// src: RTTI CDAC_Modifier_Kunkka_GhostShip_DamageDelay
// RVA 0x129cb0 (server.dll), 88 bytes. Reads "damage"/"duration" off the
// modifier's keyvalues blob, then seeds the base amount/elapsed floats.

struct CHandle
{
    unsigned int m_Index;
};

class KeyValues
{
public:
    int   GetInt(const char* pKeyName, int nDefaultValue);
    float GetFloat(const char* pKeyName, float flDefaultValue);
};

class CDAC_Modifier
{
public:
    virtual ~CDAC_Modifier();
    virtual void OnCreate();
    virtual void OnDestroy();
    virtual void OnRefresh();
    virtual void OnExpire();
    virtual void Think(float flFrameTime);

    CHandle m_hCaster;              // 0x008
    CHandle m_hTarget;              // 0x00C
    int     m_nStacks;              // 0x010
    float   m_flExpireTime;         // 0x014
    float   m_flThinkInterval;      // 0x018
    float   m_flNextThinkTime;      // 0x01C
    CHandle m_hAbility;             // 0x020
    CHandle m_hProvider;            // 0x024
    int     m_nModifierIndex;       // 0x028
    int     m_nFlags;               // 0x02C
    float   m_flBaseDuration;       // 0x030
    float   m_flBaseDamage;         // 0x034
    float   m_flRadius;             // 0x038
    float   m_flTickRate;           // 0x03C
    float   m_flAttackSpeedBonus;   // 0x040
    float   m_flMoveSpeedBonus;     // 0x044
    float   m_flArmorBonus;         // 0x048
    float   m_flMagicResistBonus;   // 0x04C
    float   m_flStatusResistBonus;  // 0x050
    float   m_flEvasionBonus;       // 0x054
    float   m_flHealthRegenBonus;   // 0x058
    float   m_flManaRegenBonus;     // 0x05C
    float   m_flLifestealBonus;     // 0x060
    float   m_flGoldBonus;          // 0x064
    float   m_flCooldownReduction;  // 0x068
    float   m_flAbilityPowerBonus;  // 0x06C
    CHandle m_hSourceAbility;       // 0x070
    int     m_nAuraRadius;          // 0x074
    int     m_nAuraLevel;           // 0x078
    int     m_nPriority;            // 0x07C
    float   m_flCreationTime;       // 0x080
    float   m_flLastThinkTime;      // 0x084
    float   m_flLastDamageTime;     // 0x088
    float   m_flMaxDuration;        // 0x08C
    float   m_flAmount;             // 0x090
    float   m_flElapsed;            // 0x094
    float   m_flAbilitySpecialValues[490]; // 0x098 .. 0x83F (kv special cache)
};

class CDAC_Modifier_Kunkka_GhostShip_DamageDelay : public CDAC_Modifier
{
public:
    void   Init(KeyValues* pKv);
    int    m_iDamage;               // 0x840
    float  m_flDuration;            // 0x844
};

void CDAC_Modifier_Kunkka_GhostShip_DamageDelay::Init(KeyValues* pKv)
{
    m_iDamage    = pKv->GetInt("damage", 0);
    m_flDuration = pKv->GetFloat("duration", 0.0f);
    m_flAmount   = 1.0f;
    m_flElapsed  = 0.0f;
}
