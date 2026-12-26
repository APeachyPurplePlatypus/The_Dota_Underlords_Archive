// src: RTTI CDAC_Modifier_Enigma_Malefice
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
    unsigned long long GetUint64(const char* pFieldName, unsigned long long nDefault);   // -> FUN_be0bd0
};

class CDAC_Modifier {
public:
    virtual ~CDAC_Modifier();
    virtual void Virt_8();
    virtual void Virt_10();
    virtual void Virt_18();
    virtual void Virt_20();
    virtual void Virt_28();
    virtual void Virt_30();
    virtual void Virt_38();
    virtual void Virt_40();
    virtual void Virt_48();
    virtual void Virt_50();
    virtual void Virt_58();
    virtual void Virt_60();
    virtual void Virt_68();
    virtual void Virt_70();
    virtual void Virt_78();
    virtual void Virt_80();
    virtual void Virt_88();
    virtual void Virt_90();
    virtual void Virt_98();
    virtual void Virt_a0();
    virtual void Virt_a8();
    virtual void Virt_b0();
    virtual void Virt_b8();
    virtual void Virt_c0();
    virtual void Virt_c8();
    virtual void Virt_d0();
    virtual void Virt_d8();
    virtual void Virt_e0();
    virtual void Virt_e8();
    virtual void Virt_f0();
    virtual void Virt_f8();
    virtual void Virt_100();
    virtual void Virt_108();
    virtual void Virt_110();
    virtual void Virt_118();
    virtual void Virt_120();
    virtual void Virt_128();
    virtual void Virt_130();
    virtual void Virt_138();
    virtual void Virt_140();
    virtual void Virt_148();
    virtual void Virt_150();
    virtual void Virt_158();
    virtual void Virt_160();
    virtual void Virt_168();
    virtual void Virt_170();
    virtual void Virt_178();
    virtual void Virt_180();
    virtual void Virt_188();
    virtual void Virt_190();
    virtual void Virt_198();
    virtual void Virt_1a0();
    virtual void Virt_1a8();
    virtual void Virt_1b0();
    virtual void Virt_1b8();
    virtual void Virt_1c0();
    virtual void Virt_1c8();
    virtual void Virt_1d0();
    virtual void Virt_1d8();
    virtual void Virt_1e0();
    virtual void Virt_1e8();
    virtual void Virt_1f0();
    virtual void Virt_1f8();
    virtual void Virt_200();
    virtual void Virt_208();
    virtual void Virt_210();
    virtual void Virt_218();
    char m_pBaseState0[0x90 - 8];
    float m_flThinkInterval;          // +0x90
    float m_flThinkTimeAccumulator;   // +0x94
    char m_pBaseState1[0x840 - 0x98];
};


class CDAC_Modifier_Enigma_Malefice : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "tick_rate"
    float m_844; // +0x844, str "stun_duration"
    int m_848; // +0x848, str "damage"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Enigma_Malefice::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetFloat("tick_rate", 0.0f);
    m_844 = pKV->GetFloat("stun_duration", 0.0f);
    m_848 = pKV->GetInt("damage", 0);
    Virt_218();
    m_flThinkInterval = m_840;
    m_flThinkTimeAccumulator = 0.0f;
}
