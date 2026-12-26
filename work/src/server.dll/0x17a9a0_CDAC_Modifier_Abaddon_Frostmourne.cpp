// src: RTTI CDAC_Modifier_Abaddon_Frostmourne
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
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
    virtual void Virt_f0(int);
    char m_pBaseState[0x840 - 8];
};


class CDAC_Modifier_Abaddon_Frostmourne : public CDAC_Modifier {
public:
    int m_840; // +0x840, str "attack_speed"
    int m_844; // +0x844, str "min_stacks"
    float m_848; // +0x848, str "silence_duration"

    void OnCreated(KeyValues* pKV);
};

void CDAC_Modifier_Abaddon_Frostmourne::OnCreated(KeyValues* pKV)
{
    m_840 = pKV->GetInt("attack_speed", 0);
    m_844 = pKV->GetInt("min_stacks", 0);
    m_848 = pKV->GetFloat("silence_duration", 0.0f);
    Virt_f0(0);
}
