// src: RTTI CDAC_Modifier_Enigma_Primordial_Bonus
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_Enigma_Primordial_Bonus : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "const"
    char m_844; // +0x844, str "const"
    char unk845[0x3];
    int m_848; // +0x848, str "const"
    char unk84c[0xc];
    int m_858; // +0x858, str "damage"
    float m_85c; // +0x85c, str "malefice_duration"
    float m_860; // +0x860, str "tick_rate"
    float m_864; // +0x864, str "stun_duration"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_848) == 0x848, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_858) == 0x858, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_85c) == 0x85c, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_860) == 0x860, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_Enigma_Primordial_Bonus, m_864) == 0x864, "layout");

void CDAC_Modifier_Enigma_Primordial_Bonus::OnCreated(KeyValues* pKV)
{
    m_840 = 0x21;
    m_844 = 0x1;
    m_848 = 0x21;
    m_858 = pKV->GetInt("damage", 0);
    m_85c = pKV->GetFloat("malefice_duration", 0.0f);
    m_860 = pKV->GetFloat("tick_rate", 0.0f);
    m_864 = pKV->GetFloat("stun_duration", 0.0f);
}
