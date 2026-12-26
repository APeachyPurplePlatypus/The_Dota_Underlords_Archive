// src: RTTI CDAC_Modifier_Lina_LagunaBlade
// server.dll RVA 0x126530, 77 bytes
// Callees 0xbe0a50 / 0xbe0910 are unattributed direct calls on the kv
// object passed in rdx; signatures recovered from argument setup:
//   int   GetInt(const char*, int)     -> eax   (r8d = default)
//   float GetFloat(const char*, float) -> xmm0  (xmm2 = default, 3rd slot)

typedef int HEntity;

struct CDAC_ModifierAttribute {     // 16 bytes
    const char* pszName;            // +0x00
    float       flValue;            // +0x08
    int         nType;              // +0x0C
};

class CDAC_ModifierKV {
public:
    int   GetInt(const char* pszKey, int nDefault);
    float GetFloat(const char* pszKey, float flDefault);
};

class CDAC_Modifier {
public:
    virtual ~CDAC_Modifier();

    HEntity m_hCaster;                          // 0x008
    HEntity m_hTarget;                          // 0x00C
    int     m_nStacks;                          // 0x010
    int     m_nModifierId;                      // 0x014
    float   m_flCreateTime;                     // 0x018
    float   m_flExpireTime;                     // 0x01C
    CDAC_ModifierAttribute m_attributes[128];   // 0x020 - 0x820
    int     m_nPriority;                        // 0x820
    int     m_nFlags;                           // 0x824
    HEntity m_hAttacker;                        // 0x828
    HEntity m_hProvider;                        // 0x82C
    HEntity m_hAbility;                         // 0x830
    int     m_nChannelTick;                     // 0x834
    float   m_flLastThinkTime;                  // 0x838
    int     m_nThinkInterval;                   // 0x83C
};

class CDAC_Modifier_Lina_LagunaBlade : public CDAC_Modifier {
public:
    int   m_nDamage;                            // 0x840
    float m_flFireDuration;                     // 0x844
    void LoadFromKeyValues(CDAC_ModifierKV* pKV);
};

void CDAC_Modifier_Lina_LagunaBlade::LoadFromKeyValues(CDAC_ModifierKV* pKV) {
    m_nDamage       = pKV->GetInt("damage", 0);
    m_flFireDuration = pKV->GetFloat("fire_duration", 0.0f);
}
